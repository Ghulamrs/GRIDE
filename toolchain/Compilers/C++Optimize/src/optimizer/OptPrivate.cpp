// **The frame's private scalars**: those named only by their own accesses, which no pointer and no call can reach.
// What is known of one outlives a call, and a store to one that nothing reads after it goes.

#include "OptFunction.h"
#include "OptPasses.h"

#include <algorithm>
#include <map>
#include <string>
#include <vector>

namespace opt {

// None where the frame's address leaves, a funclet reads the frame, or setjmp returns twice.
std::vector<Local> privateLocals(const Function &fn) {
    std::vector<Local> found;
    if (!fn.whole) return found;
    std::vector<long long> named;
    for (const Entry &e : fn.stream) {
        if (e.kind != Entry::Ins || e.dead) continue;
        const Instr &i = e.ins;
        if (i.m == "call" && i.a.text.find("setjmp") != std::string::npos) return found;
        for (const Operand *o : {&i.a, &i.b}) {
            if (o->isReg(RBP) && !isPop(i.m) && !(i.m == "mov" && i.b.isReg(RSP))) return found;
            if (o->isMem() && o->reg.id == RBP && (i.m == "lea" || o->scale != 0)) named.push_back(o->disp);
        }
    }
    std::sort(named.begin(), named.end());
    for (const Local &l : fn.locals) {
        const std::vector<long long>::const_iterator at = std::lower_bound(named.begin(), named.end(), l.disp);
        if ((at == named.end() || *at >= l.disp + l.size) && !fn.shared.overlaps(l.disp, l.size)) found.push_back(l);
    }
    return found;
}

bool removePrivateStores(Function &fn) {
    const std::vector<Local> locals = privateLocals(fn);
    if (locals.empty()) return false;
    Stream &s = fn.stream;
    Flow &f = fn.flow;
    const std::size_t n = locals.size(), nb = f.blocks.size();
    if (n * nb > 20000000) return false;
    std::map<long long, std::vector<int> > at;          // by where they start; none is wider than eight bytes
    for (std::size_t l = 0; l < n; ++l) at[locals[l].disp].push_back(static_cast<int>(l));

    auto isStore = [](const Instr &i) {
        if (i.operands != 2 || !i.b.isMem() || i.b.reg.id != RBP || i.b.scale != 0) return false;
        const bool reg = i.a.kind == Operand::Register && i.a.reg.id >= 0;
        return (isMovAny(i.m) && ((reg && i.a.reg.id < kGprs) || i.a.kind == Operand::Immediate)) ||
               ((i.m == "movsd" || i.m == "movss") && reg && i.a.reg.id >= kXmm0);
    };
    // What an instruction does to the live slots; whether it is a store nothing live reads.
    auto step = [&](const Instr &i, std::vector<bool> &live) {
        bool unread = false;
        for (const Operand *o : {&i.b, &i.a}) {
            if (!o->isMem() || o->reg.id != RBP || o->scale != 0 || i.m == "lea") continue;
            const int w = accessWidth(i, *o);
            const bool store = o == &i.b && isStore(i);
            bool wanted = false, mine = false;
            for (auto it = at.lower_bound(o->disp - 7); it != at.end() && it->first < o->disp + w; ++it)
                for (int l : it->second) {
                    const Local &slot = locals[l];
                    if (slot.disp + slot.size <= o->disp) continue;
                    mine = true;
                    wanted = wanted || live[l];
                    if (!store) live[l] = true;
                    else if (o->disp <= slot.disp && slot.disp + slot.size <= o->disp + w) live[l] = false;
                }
            // the whole store lies in private slots, or its other bytes are someone's
            if (store && mine && !wanted)
                for (auto it = at.lower_bound(o->disp - 7); it != at.end() && it->first <= o->disp; ++it)
                    for (int l : it->second)
                        if (o->disp + w <= locals[l].disp + locals[l].size) unread = true;
        }
        return unread;
    };
    // A pad's slots are live throughout the block that may leave for it.
    auto atEnd = [&](const std::vector<std::vector<bool> > &in, int b, std::vector<bool> &pads, bool &throws) {
        std::vector<bool> live(n, false);
        throws = false;
        for (int e : f.blocks[b].succs) {
            const Edge &edge = f.edges[e];
            if (edge.to == Edge::kExit) continue;
            const bool pad = edge.kind == Edge::Eh;
            for (std::size_t l = 0; l < n; ++l) if (in[edge.to][l]) { live[l] = true; if (pad) pads[l] = true; }
            throws = throws || pad;
        }
        return live;
    };
    std::vector<std::vector<bool> > in(nb, std::vector<bool>(n, false));
    bool changed = false;
    for (bool again = true, last = false; again || !last;) {
        last = !again;                                  // settled: one more turn, dropping
        again = false;
        for (int b = static_cast<int>(nb); b-- > 0;) {
            std::vector<bool> pads(n, false);
            bool throws;
            std::vector<bool> live = atEnd(in, b, pads, throws);
            for (int k = f.blocks[b].end; k-- > f.blocks[b].begin;) {
                if (s[k].kind != Entry::Ins || s[k].dead) continue;
                const bool unread = step(s[k].ins, live);
                if (throws) for (std::size_t l = 0; l < n; ++l) if (pads[l]) live[l] = true;
                if (last && unread) { s[k].dead = true; changed = true; }
            }
            if (!last && live != in[b]) { in[b].swap(live); again = true; }
        }
        if (last) break;
    }
    if (changed) f.touch();
    return changed;
}

}
