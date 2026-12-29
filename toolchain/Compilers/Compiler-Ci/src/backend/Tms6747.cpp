#include "Tms6747.h"

#include "../Source.h"

#include "../Ast.h"
#include "../optimizer/c6x/C6xSched.h"
#include "../optimizer/c6x/C6xModel.h"

#include <algorithm>
#include <cctype>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <memory>
#include <ostream>
#include <set>
#include <sstream>
#include <string>
#include <vector>

static int align8(int n) { return (n + 7) / 8 * 8; }
// The register above one: A11 for A10, the high word of the pair A11:A10.
static std::string hiOf(const char *reg) { return std::string(1, reg[0]) + std::to_string(std::atoi(reg + 1) + 1); }

// ---- the target: sizes for a 32-bit C6000 (EABI) -------------------------
int Tms6747Target::sizeOf(Kind k) const {
    switch (k) {
    case Kind::Void:                                     return 1;
    case Kind::Char: case Kind::SChar: case Kind::UChar: return 1;
    case Kind::Short: case Kind::UShort:                 return 2;
    case Kind::Int: case Kind::UInt:                     return 4;
    case Kind::Long: case Kind::ULong:                   return 4;
    case Kind::LongLong: case Kind::ULongLong:           return 8;
    case Kind::Float:                                    return 4;
    case Kind::Double: case Kind::LongDouble:            return 8;
    case Kind::Pointer:                                  return 4;
    default:
        std::fprintf(stderr, "target: no size for this type yet (tms6747)\n");
        std::exit(1);
    }
}
int Tms6747Target::alignOf(Kind k) const { return sizeOf(k); }

// ---- the backend ---------------------------------------------------------
const Abi &Tms6747Backend::abi() const {
    // C6000 EABI argument registers, in order; the result comes back in A4.
    static const char *const kIntRegs[] = {
        "A4", "B4", "A6", "B6", "A8", "B8", "A10", "B10", "A12", "B12"
    };
    // structReturnLimit 8: a struct or union of 8 bytes or less is returned in A5:A4, a larger
    // one through the hidden pointer the caller hands over in A3 - TI's rule, measured against
    // cl6x - and passed by the address of a copy (the parser gives each struct argument a slot for it).
    static const Abi kAbi = {
        kIntRegs, 10, nullptr, 0, true, 0, 8, false, false, "A0", "A0", false, true
    };
    return kAbi;
}

const char *const *Tms6747Backend::identityMacros() const {
    static const char *const kMacros[] = {
        "__tms320c6x__=1", "__TMS320C6X__=1", "__TMS320C6700__=1",
        "__TMS320C6740__=1", "__C6X__=1", "__LITTLE_ENDIAN__=1",
        // TI's cl6x spellings, which its headers and its users' code test (the electrical engineer's trial)
        "_TMS320C6X=1", "_TMS320C6740=1", "__TI_EABI__=1", "__little_endian__=1", nullptr
    };
    return kMacros;
}

std::unique_ptr<CodeGen> Tms6747Backend::codegen(std::ostream &sink) const {
    return std::unique_ptr<CodeGen>(new Tms6747(sink, target_, abi()));
}

// ---- a branch's empty delay slots, filled from its target ------------------
// The scheduler c90 shares with cpp11 leaves a branch whose test is the last thing computed as `[P] BNOP L, 5`, or as
// `[P] B L`, some packets and a `NOP m` to the fifth slot: up to five cycles in which nothing runs, each turn of a
// loop. Here, over the scheduled text of one function, those cycles take the first packets that stand at L - copied
// into the slots, under P where the branch has one - and the branch goes to a new label after them:
//
//      L:  LDB *+A12[A11], A4          L:      LDB *+A12[A11], A4
//          NOP 4                               NOP 4
//          CMPEQ 0, A4, A1             L$s5:   CMPEQ 0, A4, A1
//          ...                                 ...
//          [A1] BNOP L, 5                      [A1] B L$s5
//                                              [A1] LDB *+A12[A11], A4
//                                              NOP 4
//
// The slots run whether the branch is taken or not, and then its target does: the copies followed by L$s5 are the
// packets that followed L, in the same cycles one after another, only sooner after what came before the branch.
// So it is done where that is all the difference there is:
//   - the copies run only when the branch is taken: under its own predicate, which nothing may write from the branch
//     to the last slot (an unconditional branch's copies need none, and may have predicates of their own);
//   - nothing copied is a branch or a call, and L's own packets stay where they are, so every other way into L,
//     or to a label among them, still finds the whole of it;
//   - everything issued before the first copy has finished by it - its delay slots, and the cycles a double's
//     instruction still reads its sources - along every way to the branch within the eleven cycles the longest of
//     them takes (MPYDP): up the text, and from the slots of each branch to a label met there. The function's first
//     line and the label a call returns to (the one moved into B3) end a way: a caller's or a callee's instruction
//     still under way there would land in a register the other side is free to use, so none is. A label something
//     else names, and a branch in the slots of another, are ways not followed: no slot is filled past them;
//   - the branch is not in the slots of another, nor another in its own: a branch taken earlier would run its own
//     target there, not the copies.
// A forward branch under a predicate may take the packets that follow it instead, under the predicate's other sense
// (below). What a filling changes is the slots of some branch, which are read here as they will be: the NOPs at
// their end are not counted as cycles, since packets may stand there.
namespace {

struct SlotLine {
    c6x::Line l;                // the line without its `||`
    bool par = false;           // `||`: in the packet of the line above
    bool label = false;
    std::string name;           // a label's name; a branch's target where it is a label of the text
    bool branch = false;        // B or BNOP
    bool back = false;          // a branch to B3: the function's return
    bool barrier = false;       // a call, a loop buffer instruction, a control register move: never copied, never passed
    int nops = 0;               // a NOP's cycles; a BNOP's
    int delay = 0;              // cycles after issue until the instruction has finished
};

}   // namespace

bool skipped(const char *pass);   // CPP11_C6XSKIP, C6xSched.cpp

namespace {

class SlotFiller {
public:
    explicit SlotFiller(const std::string &text) {
        std::istringstream in(text);
        std::string raw;
        while (std::getline(in, raw)) {
            SlotLine s;
            s.par = raw.compare(0, 2, "||") == 0 && raw.size() > 2 && raw[2] == '\t';
            s.l = c6x::parse(s.par ? raw.substr(2) : raw);
            s.l.raw = raw;
            if (!s.l.instr) {
                if (!raw.empty() && raw[0] != '\t' && raw[0] != ' ' && raw.back() == ':' && !s.par) {
                    s.label = true;
                    s.name = raw.substr(0, raw.size() - 1);
                    at_[s.name] = lines_.size();
                }
            } else {
                const std::string &m = s.l.mnem;
                if (m == "NOP") s.nops = s.l.ops.empty() ? 1 : std::atoi(s.l.ops[0].c_str());
                else if (m == "B" || m == "BNOP") {
                    s.branch = true;
                    if (m == "BNOP" && s.l.ops.size() == 2) s.nops = std::atoi(s.l.ops[1].c_str());
                    else if (m == "BNOP") s.barrier = true;
                    if (!s.l.ops.empty()) {
                        const std::string &o = s.l.ops[0];
                        const std::size_t tab = o.rfind('\t');
                        s.name = tab == std::string::npos ? o : o.substr(tab + 1);
                    }
                } else if (m[0] == 'B' || m == "CALLP" || m == "MVC" || m == "IDLE" || m == "DINT" || m == "RINT" || m == "SWE" ||
                           m.compare(0, 4, "SPLO") == 0 || m.compare(0, 4, "SPKE") == 0 || m.compare(0, 4, "SPMA") == 0 || m.compare(0, 3, "RET") == 0)
                    s.barrier = m != "BITC4" && m != "BITR";
                s.delay = m.compare(0, 4, "MPYI") == 0 ? 10 : std::max(c6x::delaySlots(m), c6x::lateReads(m));
            }
            lines_.push_back(std::move(s));
        }
        const std::size_t n = lines_.size();
        // a branch to a label of this text: its target; any other name of a label in a line: a way in not followed
        for (std::size_t i = 0; i < n; i++) {
            SlotLine &s = lines_[i];
            if (s.label || s.l.raw.empty()) continue;
            if (s.branch && at_.count(s.name)) { jumpers_[s.name].push_back(i); continue; }
            if (s.branch) { s.back = s.name == "B3"; s.name.clear(); }
            namesIn(s.l.raw, (s.l.mnem == "MVKL" || s.l.mnem == "MVKH") && s.l.ops.size() == 2 && s.l.ops[1] == "B3" ? returns_ : unknown_);
        }
        // the five cycles of text after each branch: a branch among them is in the slots of another, and neither's
        // target is followed; a NOP that ends them is one a filling may replace
        inSlots_.assign(n, false);
        slotNop_.assign(n, false);
        for (std::size_t i = 0; i < n; i++) {
            if (!lines_[i].branch && !lines_[i].barrier) continue;
            std::size_t end;
            const bool whole = slotsEnd(i, end);
            if (!whole && !lines_[i].name.empty()) unknown_.insert(lines_[i].name);
            int c = lines_[i].branch ? lines_[i].nops : 0;
            for (std::size_t k = packetEnd(i) + 1; k < n && c < 5; k++) {
                SlotLine &t = lines_[k];
                if (t.label || !t.l.instr) continue;
                inSlots_[k] = true;
                if (t.branch && !t.name.empty()) unknown_.insert(t.name);
                if (!t.par) c += t.nops && !t.branch ? t.nops : 1;
                if (whole && lines_[i].branch && c == 5 && t.nops && !t.branch) slotNop_[k] = true;
            }
        }
        at0_ = at_;
        slotNop0_ = slotNop_;
    }

    // As it was made from its text: what a step wrote of its own is taken back - the NOPs extend() counts its way,
    // a label a scan added, a name asked of the labels and not among them, and the marks of a walk. **A step that
    // changes nothing leaves the text as it was, and the next reads the same text**: the text was read line by line
    // again for each of the seven steps, which was a fifth of the compiler's time on a file of small functions.
    void fresh() {
        if (at_.size() != at0_.size()) at_ = at0_;
        slotNop_ = slotNop0_;
        seen_.clear(); pred_.clear();
        slack_ = 0; work_ = 0; ok_ = true; exact_ = false;
    }

    // `defer`: a branch whose target extend() may take whole - through a second branch - is left for it, and filled
    // from what follows by the run after, without `defer`, where extend() did not.
    std::string run(bool defer = false) {
        const std::size_t n = lines_.size();
        std::map<std::size_t, std::vector<std::string> > after;     // lines put after line i
        std::map<std::size_t, std::string> instead;                 // line i as it is now written ("" for none)
        std::map<std::size_t, std::map<int, std::string> > labelAt;  // the labels before line i (0), or so many cycles into its NOP
        bool any = false;
        for (std::size_t i = 0; i < n; i++) {
            const SlotLine &b = lines_[i];
            if (!b.branch || b.barrier || !(b.nops == 0 || b.nops == 5) || inSlots_[i]) continue;
            if (b.name.empty() && !(b.back && !b.l.pred.empty())) continue;
            const std::string pred = b.l.pred;
            const std::string predReg = pred.empty() ? std::string() : pred[0] == '!' ? pred.substr(1) : pred;
            // the packet of the branch, and what stands in its slots before the NOPs at their end
            std::size_t head = i;
            while (head > 0 && lines_[head].par) head--;
            const std::size_t last = packetEnd(i);
            slack_ = 5; work_ = 0; ok_ = true; seen_.clear(); pred_ = predReg;
            for (std::size_t k = head; k <= last && ok_; k++) if (k != i) look(lines_[k], 0);
            std::size_t nopLine = n;        // form two: the NOP that ends the slots
            int room = 5;
            if (b.nops == 0) {
                int c = 0;
                std::size_t k = last + 1;
                for (; k < n && ok_; k++) {
                    const SlotLine &t = lines_[k];
                    if (t.label || t.l.raw.empty()) { ok_ = false; break; }
                    if (!t.l.instr) continue;
                    if (t.nops && !t.branch) break;
                    // a branch among them - one extend() threaded there - goes its own way before the slots end: what
                    // stands at this one's target is then not what runs after them
                    if (t.branch) { ok_ = false; break; }
                    if (!t.par) c++;
                    if (c > 4) { ok_ = false; break; }
                    look(t, -c);
                }
                if (!ok_ || k >= n || c + lines_[k].nops != 5) continue;
                nopLine = k; room = lines_[k].nops;
            }
            if (!ok_ || head == 0) continue;
            back(head - 1, 1);
            if (!ok_) continue;
            room = std::min(room, 5 + slack_);
            if (room <= 0) continue;
            // the packets from line t on, up to the room there is, under predicate p: at the target (through its
            // labels: other ways in, to packets that are copied all the same), or after the slots (to the first label)
            std::vector<std::string> copies;
            int taken = 0, into = 0;        // into: the cycles taken of the NOP at t
            std::size_t t = 0;
            auto gather = [&](std::size_t from, const std::string &p, bool target) {
                copies.clear(); taken = 0; into = 0;
                for (t = from; t < n && taken < room; ) {
                    const SlotLine &s = lines_[t];
                    if (s.label && target) { t++; continue; }
                    if (!s.l.instr || s.par) break;
                    if (s.nops && !s.branch) {
                        const int k = std::min(s.nops, room - taken);
                        copies.push_back("\tNOP\t" + std::to_string(k));
                        taken += k;
                        if (k < s.nops) { into = k; break; }
                        t++;
                        continue;
                    }
                    std::size_t e = t;
                    while (e + 1 < n && lines_[e + 1].par) e++;
                    // (of what follows the branch, a packet that writes the predicate may be the last one taken: it
                    // reads the predicate as the others do, and whichever way the branch goes leaves it as it would
                    // have been. Not of the target: extend(), below, goes on from the copies and wants P whole.)
                    bool fine = true, last = false;
                    for (std::size_t k = t; k <= e && fine; k++) {
                        const SlotLine &q = lines_[k];
                        if (q.branch || q.barrier || !q.l.instr || q.nops) fine = false;
                        else if (!p.empty() && !q.l.pred.empty()) fine = false;
                        else if (!p.empty() && writes(q.l, predReg)) { if (target) fine = false; else last = true; }
                    }
                    if (!fine) break;
                    for (std::size_t k = t; k <= e; k++) {
                        std::string raw = lines_[k].l.raw;
                        if (!p.empty()) raw.insert(lines_[k].par ? 3 : 1, "[" + p + "]\t");
                        copies.push_back(raw);
                    }
                    taken++;
                    t = e + 1;
                    if (last) break;
                }
                // one place for so many cycles past the target, whichever way the copying ended: past the labels there
                while (target && into == 0 && t < n && lines_[t].label) t++;
                if (t >= n) taken = 0;
            };
            // What extend(), below, may yet make of the target: the cycles it could take by its rules - a packet that
            // writes the predicate, lines under it after that, a branch and all that is left with it.
            auto reach = [&](std::size_t from) -> int {
                int got = 0;
                bool rewritten = false;
                for (std::size_t k = from; k < n && got < room; ) {
                    const SlotLine &s = lines_[k];
                    if (s.label) { k++; continue; }
                    if (!s.l.instr || s.par || inSlots_[k] || (k >= head && k <= last)) break;
                    if (s.nops && !s.branch) { got += s.nops; k++; continue; }
                    const std::size_t e = packetEnd(k);
                    bool fine = true, branchHere = false, writesPred = false;
                    for (std::size_t q = k; q <= e && fine; q++) {
                        const SlotLine &x = lines_[q];
                        if (x.barrier || !x.l.instr || (x.nops && !x.branch)) fine = false;
                        else if (x.branch) { if (x.name.empty() || !at_.count(x.name) || (x.nops != 0 && x.nops != 5)) fine = false; else branchHere = true; }
                        if (!fine) break;
                        if (!pred.empty()) {
                            if (x.l.pred != pred && !(x.l.pred.empty() && !rewritten)) fine = false;
                            if (writes(x.l, predReg)) writesPred = true;
                        }
                    }
                    if (!fine) break;
                    if (branchHere) return room;
                    if (writesPred) rewritten = true;
                    got++;
                    k = e + 1;
                }
                return std::min(got, room);
            };
            const int slotNops = b.nops == 5 ? 5 : lines_[nopLine].nops;
            // **A branch forward, under a predicate: what follows it goes into the slots, under the predicate's other
            // sense** - the packets up to the first label, moved, so that the way on past the branch waits for nothing;
            // taken, the branch finds them switched off. Where that is more cycles than the target would give.
            if (!pred.empty() && (b.name.empty() || at_[b.name] > i) && !(mode_ && mode_[0] == '1')) {
                const std::size_t first = (b.nops == 5 ? last : nopLine) + 1;
                gather(first, pred[0] == '!' ? pred.substr(1) : "!" + pred, false);
                const int fall = taken;
                const std::size_t fallEnd = t;
                const int fallInto = into;
                const std::vector<std::string> moved = copies;
                if (b.name.empty()) taken = 0;      // a return under a predicate: only what follows it can fill its slots
                else gather(at_[b.name] + 1, pred, true);
                if (fall > taken && defer && b.nops == 5 && !b.name.empty() && reach(at_[b.name] + 1) >= fall) continue;
                if (fall > taken) {
                    std::vector<std::string> put;
                    if (slotNops > fall) put.push_back("\tNOP\t" + std::to_string(slotNops - fall));
                    put.insert(put.end(), moved.begin(), moved.end());
                    for (std::size_t k = first; k < fallEnd; k++) instead[k] = "";
                    if (fallInto > 0) instead[fallEnd] = "\tNOP\t" + std::to_string(lines_[fallEnd].nops - fallInto);
                    if (b.nops == 5) {
                        std::string raw = b.l.raw;
                        const std::size_t m = raw.rfind("BNOP"), comma = raw.rfind(", 5");
                        if (m == std::string::npos || comma == std::string::npos) continue;
                        raw.erase(comma);
                        raw.replace(m, 4, "B");
                        instead[i] = raw;
                        after[last] = put;
                    } else { instead[nopLine] = ""; after[nopLine] = put; }
                    any = true;
                    continue;
                }
            } else if (b.name.empty()) continue;
            else gather(at_[b.name] + 1, pred, true);
            // NOPs alone are worth their cycles too; nothing taken is nothing done
            if (taken == 0) continue;
            std::string &label = labelAt[t][into];
            if (label.empty()) {
                label = b.name + "$s" + std::to_string(taken);
                while (at_.count(label)) label += "x";      // an earlier run's label of that name, wherever it stands
            }
            // the branch names the new label, as a B; the NOPs left go before the copies
            std::string raw = b.l.raw;
            const std::size_t namePos = raw.rfind(b.name);
            if (namePos == std::string::npos) { continue; }
            raw = raw.substr(0, namePos) + label;
            if (b.nops == 5) {
                const std::size_t m = raw.rfind("BNOP");
                if (m == std::string::npos) continue;
                raw.replace(m, 4, "B");
            }
            instead[i] = raw;
            std::vector<std::string> put;
            const int left = slotNops - taken;
            if (left > 0) put.push_back("\tNOP\t" + std::to_string(left));
            put.insert(put.end(), copies.begin(), copies.end());
            if (b.nops == 5) after[last] = put;
            else { instead[nopLine] = ""; after[nopLine] = put; }
            any = true;
        }
        if (!any) return std::string();
        std::string out;
        for (std::size_t i = 0; i < n; i++) {
            const SlotLine &s = lines_[i];
            std::map<std::size_t, std::map<int, std::string> >::const_iterator la = labelAt.find(i);
            if (la != labelAt.end() && s.nops && !s.branch && la->second.rbegin()->first > 0) {
                // a NOP with labels inside it: its cycles in pieces
                int done = 0;
                for (std::map<int, std::string>::const_iterator p = la->second.begin(); p != la->second.end(); ++p) {
                    if (p->first > done) { out += "\tNOP\t" + std::to_string(p->first - done) + "\n"; done = p->first; }
                    out += p->second + ":\n";
                }
                if (s.nops > done) out += "\tNOP\t" + std::to_string(s.nops - done) + "\n";
            } else {
                if (la != labelAt.end()) out += la->second.begin()->second + ":\n";
                std::map<std::size_t, std::string>::const_iterator in = instead.find(i);
                if (in == instead.end()) out += s.l.raw + "\n";
                else if (!in->second.empty()) out += in->second + "\n";
            }
            std::map<std::size_t, std::vector<std::string> >::const_iterator a = after.find(i);
            if (a != after.end()) for (std::size_t k = 0; k < a->second.size(); k++) out += a->second[k] + "\n";
        }
        return out;
    }

    // **A load the next packet moves on is loaded where it goes.** The backend works in A4, so `a[i] op b[i]` reaches
    // the scheduler as a load into A4, a move out of it and a second load into A4, and below -O2 - no register is
    // given another name there - it leaves them so: the second load waiting for the move, the move for the first:
    //
    //      LDW *+A13[A10], A4                          LDW *+A13[A10], A16
    //      NOP 4                                       LDW *+A12[A10], A4 || ADD 1, A10, A10
    //      MV A4, A16 || LDW *+A12[A10], A4 || ...     NOP 4
    //      NOP 4
    //
    // Done where the move's packet loads the first register anew and reads it nowhere else, names the second register
    // nowhere else, and the four cycles after it name neither: the first value is then read by the move alone, and the
    // second register has its value five cycles after the load, as before, with nothing between that names it. The packet
    // runs four cycles sooner after what came before the load, so that must have finished (as for the slots, above),
    // and no branch's slots may hold these lines.
    std::string direct() {
        const std::size_t n = lines_.size();
        std::map<std::size_t, std::string> instead;
        for (std::size_t a = 0; a + 3 < n; a++) {
            const SlotLine &ld = lines_[a];
            if (!ld.l.instr || ld.par || !ld.l.pred.empty() || !c6x::isLoad(ld.l.mnem) || ld.l.ops.size() != 2) continue;
            const std::string X = ld.l.ops[1];
            if (X.find(':') != std::string::npos || !c6x::bitOf(X)) continue;
            const std::size_t nop = packetEnd(a) + 1;
            if (nop + 1 >= n || lines_[nop].branch || lines_[nop].nops != 4) continue;
            const std::size_t p = nop + 1, e = packetEnd(p);
            if (!lines_[p].l.instr || lines_[p].nops || lines_[p].par) continue;
            std::size_t mv = n;
            bool reload = false, fine = !inSlots_[a] && !inSlots_[nop];
            // what shares the load's packet is a cycle before the move's now: nothing that takes longer
            for (std::size_t k = a + 1; k < nop && fine; k++) if (lines_[k].delay || lines_[k].branch || lines_[k].barrier) fine = false;
            std::string R;
            for (std::size_t k = p; k <= e && fine; k++) {
                const SlotLine &q = lines_[k];
                std::vector<std::string> r, w;
                c6x::readsAndWrites(q.l, r, w);
                if (q.branch || q.barrier || inSlots_[k]) fine = false;
                else if (mv == n && q.l.mnem == "MV" && q.l.pred.empty() && q.l.ops.size() == 2 && q.l.ops[0] == X) { mv = k; R = q.l.ops[1]; }
                else if (c6x::has(r, X)) fine = false;
                else if (c6x::isLoad(q.l.mnem) && q.l.pred.empty() && q.l.ops.size() == 2 && q.l.ops[1] == X) reload = true;
                else if (c6x::has(w, X)) fine = false;
            }
            if (!fine || mv == n || !reload || R == X || R.find(':') != std::string::npos || !c6x::bitOf(R)) continue;
            for (std::size_t k = p; k <= e && fine; k++) {
                if (k == mv) continue;
                std::vector<std::string> r, w;
                c6x::readsAndWrites(lines_[k].l, r, w);
                if (c6x::has(r, R) || c6x::has(w, R)) fine = false;
            }
            // the four cycles after the move's packet: nothing there reads or writes either register, and no label
            // stands among them - a branch may: where it goes is reached later than that
            int c = 0;
            for (std::size_t k = e + 1; fine && c < 4; k++) {
                if (k >= n) { fine = false; break; }
                const SlotLine &q = lines_[k];
                if (q.label || q.barrier || q.l.raw.empty()) fine = false;
                if (!q.l.instr) continue;
                std::vector<std::string> r, w;
                c6x::readsAndWrites(q.l, r, w);
                if (c6x::has(r, R) || c6x::has(w, R) || c6x::has(r, X) || c6x::has(w, X)) fine = false;
                if (!q.par) c += q.branch ? 1 + q.nops : q.nops ? q.nops : 1;
            }
            if (!fine) continue;
            slack_ = 5; work_ = 0; ok_ = true; seen_.clear(); pred_.clear();
            if (a > 0) back(a - 1, 1);
            if (!ok_ || slack_ < 0) continue;
            const std::string &raw = ld.l.raw;
            instead[a] = raw.substr(0, raw.rfind(", ")) + ", " + R;
            instead[nop] = "";
            instead[mv] = "";
            if (mv == p) instead[p + 1] = lines_[p + 1].l.raw.substr(2);     // the packet's next line leads it
            a = e;
        }
        if (instead.empty()) return std::string();
        std::string out;
        for (std::size_t i = 0; i < n; i++) {
            std::map<std::size_t, std::string>::const_iterator in = instead.find(i);
            if (in == instead.end()) out += lines_[i].l.raw + "\n";
            else if (!in->second.empty()) out += in->second + "\n";
        }
        return out;
    }

    // **A filled branch takes more of its target, through the branch that is there.** After the filling above, the
    // slots of `[P] B L` are some NOPs and then the copies it could take - which stopped at the first packet of L that
    // writes P, has a predicate or is a branch. A loop's way round is often just that: a step, the test into P and
    // the branch back,
    //
    //      [A1] B L$s1             L:    ADD 1, A11, A11           [A1] B L$s1$t4
    //      NOP 4                   L$s1: CMPLT A11, A30, A1        [A1] ADD 1, A11, A11
    //      [A1] ADD 1, A11, A11          [A1] B head               [A1] CMPLT A11, A30, A1
    //                                    [A1] LDB *+A12[A11], A4   [A1] B head
    //                                    NOP 4                     [A1] LDB *+A12[A11], A4
    //                                                              NOP 1           and L$s1$t4 one cycle into the NOP 4
    //
    // and the six cycles of the second branch are spent again. So the NOPs before the copies take what follows:
    //   - a packet that writes P, under P as the others: it runs only when the branch is taken, and leaves P alone when
    //     it is not;
    //   - after it, only lines that are under P in the same sense already, as they stand: taken, they see the new P as
    //     they do at L; not taken, P is as it was and switches them off;
    //   - among those, one branch to a label of the text, not itself in another's slots: it is issued in a slot of the
    //     first, whose target is then so many cycles into the second's own slots, where the second is still to come
    //     - five cycles after it was issued either way, with the same packets between.
    // The copies already there move up by the cycles taken, all under P (or the branch has no predicate): not taken,
    // they were switched off; taken, they are followed by what followed them at L. What was issued before the branch
    // must have finished by the first of them, as above - with the NOPs that lead a branch's slots counted as no
    // cycles, since this may take them. Several in one pass where they share no lines; the text is read again after.
    std::string extend() {
        const std::size_t n = lines_.size();
        slotNop_.assign(n, false);
        for (std::size_t i = 0; i < n; i++) {
            if (!lines_[i].branch) continue;
            const std::size_t k = packetEnd(i) + 1;
            if (k < n && lines_[k].nops && !lines_[k].branch) slotNop_[k] = true;
        }
        std::map<std::size_t, std::vector<std::string> > after;
        std::map<std::size_t, std::string> instead;
        std::map<std::size_t, std::map<int, std::string> > labelAt;
        std::set<std::string> made;
        std::vector<bool> dirty(n, false);
        bool any = false;
        for (std::size_t i = 0; i < n; i++) {
            const SlotLine &b = lines_[i];
            if (!b.branch || b.barrier || (b.nops != 0 && b.nops != 5) || inSlots_[i] || b.name.empty() || !at_.count(b.name)) continue;
            const std::string pred = b.l.pred;
            const std::string predReg = pred.empty() ? std::string() : pred[0] == '!' ? pred.substr(1) : pred;
            // (a BNOP of five, which the filling left alone: all its cycles are free, and it is taken only with a
            // second branch - what follows it may be the better filling otherwise, and comes after)
            const bool whole = b.nops == 5;
            const std::size_t head = packetHead(i), last = packetEnd(i), nopLine = whole ? last : last + 1;
            if (!whole && (nopLine >= n || !lines_[nopLine].nops || lines_[nopLine].branch || lines_[nopLine].par || lines_[nopLine].nops > 5)) continue;
            const int r = whole ? 5 : lines_[nopLine].nops;
            // the slots: the NOP, then packets under the branch's predicate that leave it alone, five cycles in all
            int c = r;
            std::size_t end = nopLine;
            bool shape = true;
            for (std::size_t k = nopLine + 1; !whole && (c < 5 || (k < n && lines_[k].par)); k++) {
                if (k >= n) { shape = false; break; }
                const SlotLine &t = lines_[k];
                if (t.label || !t.l.instr || t.branch || t.barrier || t.nops) { shape = false; break; }
                if (!pred.empty() && (t.l.pred != pred || writes(t.l, predReg))) { shape = false; break; }
                if (!t.par) c++;
                end = k;
            }
            if (!shape || c != 5) continue;
            bool clean = true;
            for (std::size_t k = head; k <= end && clean; k++) if (dirty[k]) clean = false;
            if (!clean) continue;
            slack_ = 5; work_ = 0; ok_ = true; seen_.clear(); pred_ = predReg;
            for (std::size_t k = head; k <= last && ok_; k++) if (k != i) look(lines_[k], 0);
            if (!ok_ || head == 0) continue;
            back(head - 1, 1);
            if (!ok_) continue;
            const int room = std::min(r, std::min(5, 5 + slack_) - (5 - r));
            if (room <= 0) continue;
            std::vector<std::string> copies;
            int taken = 0, into = 0;
            bool rewritten = false, threaded = false;
            const std::size_t from = at_[b.name] + 1;
            std::size_t t = from;
            while (t < n && taken < room) {
                const SlotLine &s = lines_[t];
                if (s.label) { t++; continue; }
                if (!s.l.instr || s.par || dirty[t] || (t >= head && t <= end)) break;
                if (!threaded && inSlots_[t]) break;        // a branch still on its way there
                if (s.nops && !s.branch) {
                    const int k = std::min(s.nops, room - taken);
                    copies.push_back("\tNOP\t" + std::to_string(k));
                    taken += k;
                    if (k < s.nops) { into = k; break; }
                    t++;
                    continue;
                }
                const std::size_t e = packetEnd(t);
                bool fine = true, branchHere = false, writesPred = false;
                for (std::size_t k = t; k <= e && fine; k++) {
                    const SlotLine &q = lines_[k];
                    if (q.barrier || !q.l.instr || q.nops || dirty[k]) fine = false;
                    else if (q.branch) {
                        if (threaded || branchHere || q.name.empty() || !at_.count(q.name) || inSlots_[k]) fine = false;
                        branchHere = true;
                    }
                    if (!fine) break;
                    if (!pred.empty()) {
                        if (q.l.pred != pred && !(q.l.pred.empty() && !rewritten)) fine = false;
                        if (writes(q.l, predReg)) writesPred = true;
                    }
                }
                if (!fine) break;
                for (std::size_t k = t; k <= e; k++) {
                    std::string raw = lines_[k].l.raw;
                    if (!pred.empty() && lines_[k].l.pred.empty()) raw.insert(lines_[k].par ? 3 : 1, "[" + pred + "]\t");
                    copies.push_back(raw);
                }
                if (writesPred) rewritten = true;
                if (branchHere) threaded = true;
                taken++;
                t = e + 1;
            }
            while (into == 0 && t < n && lines_[t].label) t++;
            // (its own packet is a place like another: a loop of one block then tests in its last slot, not at its head)
            if (taken == 0 || t >= n || (t > head && t <= end) || dirty[t] || (whole && !threaded)) continue;
            std::string raw = b.l.raw;
            const std::size_t namePos = raw.rfind(b.name), bnop = raw.rfind("BNOP");
            if (namePos == std::string::npos || (whole && (bnop == std::string::npos || bnop > namePos))) continue;
            std::string &label = labelAt[t][into];
            if (label.empty()) {
                label = b.name + "$t" + std::to_string(taken);
                while (at_.count(label) || made.count(label)) label += "x";
                made.insert(label);
            }
            instead[i] = raw.substr(0, namePos) + label;
            if (whole) {
                instead[i].replace(bnop, 4, "B");
                if (r > taken) copies.insert(copies.begin(), "\tNOP\t" + std::to_string(r - taken));
            } else instead[nopLine] = r > taken ? "\tNOP\t" + std::to_string(r - taken) : std::string();
            after[end] = copies;
            for (std::size_t k = head; k <= end; k++) dirty[k] = true;
            for (std::size_t k = from; k <= t; k++) dirty[k] = true;
            any = true;
        }
        if (!any) return std::string();
        std::string out;
        for (std::size_t i = 0; i < n; i++) {
            const SlotLine &s = lines_[i];
            std::map<std::size_t, std::map<int, std::string> >::const_iterator la = labelAt.find(i);
            if (la != labelAt.end() && la->second.rbegin()->first > 0) {
                int done = 0;
                for (std::map<int, std::string>::const_iterator p = la->second.begin(); p != la->second.end(); ++p) {
                    if (p->first > done) { out += "\tNOP\t" + std::to_string(p->first - done) + "\n"; done = p->first; }
                    out += p->second + ":\n";
                }
                if (s.nops > done) out += "\tNOP\t" + std::to_string(s.nops - done) + "\n";
            } else {
                if (la != labelAt.end()) out += la->second.begin()->second + ":\n";
                std::map<std::size_t, std::string>::const_iterator in = instead.find(i);
                if (in == instead.end()) out += s.l.raw + "\n";
                else if (!in->second.empty()) out += in->second + "\n";
            }
            std::map<std::size_t, std::vector<std::string> >::const_iterator a = after.find(i);
            if (a != after.end()) for (std::size_t k = 0; k < a->second.size(); k++) out += a->second[k] + "\n";
        }
        return out;
    }

    // **A test nothing reads, alone in its cycle, goes and takes the cycle with it.** A pipelined loop's last turn
    // still makes the kernel's test, and the packet after it makes the exit's into the same register:
    //
    //      CMPLT A10, A3, A1
    //      CMPLT A10, A30, A1
    //
    // The line is a compare of no delay slots, under no predicate, the only one of its packet; the next packet - no
    // label between - writes the register under no predicate and reads it nowhere. What follows runs a cycle sooner
    // after what came before, which must have finished (as for the slots, above), and no branch's slots hold the line.
    std::string dropTests() {
        const std::size_t n = lines_.size();
        std::vector<bool> gone(n, false);
        bool any = false;
        for (std::size_t c = 1; c + 1 < n; c++) {
            const SlotLine &s = lines_[c];
            if (!s.l.instr || s.par || lines_[c + 1].par || s.l.mnem.compare(0, 3, "CMP") != 0 || !s.l.pred.empty() || s.delay != 0 ||
                inSlots_[c] || s.l.ops.size() != 3)
                continue;
            const std::string &R = s.l.ops[2];
            if (!c6x::bitOf(R)) continue;
            bool written = false, fine = true;
            for (std::size_t k = c + 1; k <= packetEnd(c + 1) && fine; k++) {
                const SlotLine &q = lines_[k];
                if (!q.l.instr || q.barrier || q.branch || q.nops) { fine = false; break; }
                std::vector<std::string> r, w;
                c6x::readsAndWrites(q.l, r, w);
                if (c6x::has(r, R)) fine = false;
                if (c6x::has(w, R) && q.l.pred.empty() && q.delay == 0) written = true;
            }
            if (!fine || !written) continue;
            slack_ = 5; work_ = 0; ok_ = true; seen_.clear(); pred_.clear();
            back(c - 1, 0);
            if (!ok_ || slack_ < 0) continue;
            gone[c] = true;
            any = true;
        }
        if (!any) return std::string();
        std::string out;
        for (std::size_t i = 0; i < n; i++) if (!gone[i]) out += lines_[i].l.raw + "\n";
        return out;
    }

    // **A scan of one block takes six cycles a turn, not seven** - `while (a[i] < p) i++`, as the filling leaves it:
    //
    //      L:  CMPLT   A4, A13, A1                     L:  CMPLT   A4, A13, A1
    //          [A1] ADD 1, A10, A10                    ||  ADD     4, A12, A17
    //      ||  [A1] B  L                               L$q:
    //          [A1] LDW *+A12[A10], A4                     [A1] B  L$q
    //          NOP     4                               ||  [A1] LDW *+A17[A10], A4
    //                                                  ||  [A1] ADD 1, A10, A10
    //                                                      NOP     4
    //                                                      CMPLT   A4, A13, A1
    //
    // The load waited a cycle for its index. It goes into the branch's packet and reads the index as it was, from a
    // base moved by the step - made in the test's packet on the way in, in a register the function names nowhere -
    // and the test is the branch's last slot, where the load has landed. The way out runs that test once more, over
    // what it read before: the same answer. Where what follows the loop is a load and its four cycles, reached from
    // nowhere else, the load takes the first slot under the predicate's other sense and its wait is the slots:
    //
    //              [!A1] LDW *+A12[A11], A4
    //              NOP     3
    //              CMPLT   A4, A13, A1         (reads A4 a cycle before that load lands)
    //
    // Every line runs as often as it did and in its order. Nothing issued before L is still under way there, by
    // any way in (as for the slots, above; the NOPs counted as they stand - this is the last pass).
    std::string scanLoops() {
        const std::size_t n = lines_.size();
        // (the registers the text names, listed when a place is found that needs a free one - few texts have one)
        std::set<std::string> namedList;
        bool namedMade = false;
        auto named = [&]() -> std::set<std::string> & {
            if (namedMade) return namedList;
            namedMade = true;
            for (std::size_t i = 0; i < n; i++) {
                const std::string &raw = lines_[i].l.raw;
                for (std::size_t a = 0; a < raw.size(); ) {
                    if (!nameChar(raw[a])) { a++; continue; }
                    std::size_t b = a;
                    while (b < raw.size() && nameChar(raw[b])) b++;
                    if (raw[a] == 'A' || raw[a] == 'B') namedList.insert(raw.substr(a, b - a));
                    a = b;
                }
            }
            return namedList;
        };
        std::map<std::size_t, std::vector<std::string> > instead;
        auto body = [](const std::string &raw) { return raw.compare(0, 2, "||") == 0 ? raw.substr(2) : raw; };
        for (std::size_t c = 1; c + 4 < n; c++) {
            const SlotLine &cmp = lines_[c];
            // 1.34: the loop as the IR turns it (the step first, then the load) comes out of the filling as
            // `L: NOP 1; CMP; [P] B L; [P] ADD k, I, I; [P] LDW *+base[I], D; NOP 3` - eight cycles; the same six
            const bool waited = c >= 2 && !lines_[c - 1].label && lines_[c - 1].nops == 1 && !lines_[c - 1].branch && !lines_[c - 1].par && lines_[c - 2].label;
            if (!cmp.l.instr || cmp.par || cmp.l.mnem.compare(0, 3, "CMP") != 0 || !cmp.l.pred.empty() || cmp.delay != 0 ||
                cmp.l.ops.size() != 3 || inSlots_[c] || !(lines_[c - 1].label || waited))
                continue;
            const bool serial = !lines_[c + 1].par && !lines_[c + 2].par && !lines_[c + 3].par && !lines_[c + 4].par && lines_[c + 1].branch && lines_[c + 4].nops == 3;
            if (waited && !serial) continue;
            if (!serial && (lines_[c + 1].par || !lines_[c + 2].par || lines_[c + 3].par || lines_[c + 4].par)) continue;
            if (c + 5 < n && lines_[c + 5].par) continue;
            const std::size_t bi = serial || lines_[c + 1].branch ? c + 1 : c + 2, si = bi == c + 1 ? c + 2 : c + 1;
            const SlotLine &br = lines_[bi], &step = lines_[si], &ld = lines_[c + 3], &nop = lines_[c + 4];
            if (!br.branch || br.barrier || br.nops != 0 || br.name.empty() || inSlots_[bi] || step.branch || !step.l.instr) continue;
            bool own = false;
            for (std::size_t k = waited ? c - 1 : c; k-- > 0 && lines_[k].label; ) if (lines_[k].name == br.name) own = true;
            const std::string &P = cmp.l.ops[2], &pred = br.l.pred;
            if (!own || (pred != P && pred != "!" + P)) continue;
            if (step.l.pred != pred || step.l.mnem != "ADD" || step.l.ops.size() != 3 || step.l.ops[1] != step.l.ops[2]) continue;
            const std::string &I = step.l.ops[1];
            char *end = nullptr;
            const long k = std::strtol(step.l.ops[0].c_str(), &end, 10);
            if (end == step.l.ops[0].c_str() || *end) continue;
            if (!ld.l.instr || ld.l.pred != pred || ld.l.ops.size() != 2 || ld.delay != 4 || nop.nops != (serial ? 3 : 4) || nop.branch) continue;
            const std::string &m = ld.l.mnem, &mem = ld.l.ops[0], &D = ld.l.ops[1];
            const int scale = m == "LDW" ? 4 : m == "LDH" || m == "LDHU" ? 2 : m == "LDB" || m == "LDBU" ? 1 : 0;
            const std::size_t open = mem.find('[');
            if (!scale || mem.compare(0, 2, "*+") != 0 || open == std::string::npos || mem.substr(open) != "[" + I + "]") continue;
            const std::string base = mem.substr(2, open - 2);
            const long by = k * scale;
            if (!c6x::bitOf(base) || !c6x::bitOf(I) || !c6x::bitOf(D) || base[0] != I[0] || by == 0 || by < -16 || by > 15) continue;
            if (D == I || D == base || D == P || I == P || base == P || base == I) continue;
            std::string T;
            for (int r = 16; r < 32 && T.empty(); r++) {
                const std::string name = std::string(1, base[0]) + std::to_string(r);
                if (!named().count(name)) T = name;
            }
            if (T.empty()) continue;
            exact_ = true; slack_ = 5; work_ = 0; ok_ = true; seen_.clear(); pred_.clear();
            seen_.insert(std::make_pair(bi, 0));            // its own branch: what that leaves under way is the load, seen to here
            back(c - 1, 0);
            exact_ = false;
            if (!ok_ || slack_ < 0) continue;
            named().insert(T);
            // what follows: labels nothing names, a load, its four cycles
            std::size_t f = c + 5, wait = 0;
            bool lone = true;
            for (; f < n && lines_[f].label; f++)
                if (jumpers_.count(lines_[f].name) || unknown_.count(lines_[f].name) || returns_.count(lines_[f].name)) lone = false;
            std::string early;
            if (lone && f + 1 < n && !inSlots_[f]) {
                const SlotLine &l2 = lines_[f], &n2 = lines_[f + 1];
                std::vector<std::string> r, w;
                if (l2.l.instr) c6x::readsAndWrites(l2.l, r, w);
                if (l2.l.instr && !l2.par && !n2.par && l2.l.pred.empty() && l2.delay == 4 && c6x::isLoad(l2.l.mnem) && w.size() == 1 && w[0] != P &&
                    !c6x::has(r, P) && n2.nops >= 4 && !n2.branch && !(f + 2 < n && lines_[f + 2].par)) {
                    early = l2.l.raw;
                    early.insert(1, "[" + (pred[0] == '!' ? pred.substr(1) : "!" + pred) + "]\t");
                    wait = f + 1;
                }
            }
            std::string label = br.name + "$q";
            while (at_.count(label)) label += "x";
            at_[label] = c;
            std::string jump = body(br.l.raw), load = body(ld.l.raw);
            const std::size_t namePos = jump.rfind(br.name), memPos = load.find(mem);
            if (namePos == std::string::npos || memPos == std::string::npos) continue;
            jump = jump.substr(0, namePos) + label;
            load.replace(memPos, mem.size(), "*+" + T + "[" + I + "]");
            std::vector<std::string> &put = instead[c];
            put.push_back(cmp.l.raw);
            put.push_back("||\tADD\t" + std::to_string(by) + ", " + base + ", " + T);
            put.push_back(label + ":");
            put.push_back(jump);
            put.push_back("||" + load);
            put.push_back("||" + body(step.l.raw));
            if (early.empty()) put.push_back("\tNOP\t4");
            else { put.push_back(early); put.push_back("\tNOP\t3"); }
            put.push_back(cmp.l.raw);
            for (std::size_t k2 = c + 1; k2 <= c + 4; k2++) instead[k2];
            if (wait) {
                instead[wait - 1];
                std::vector<std::string> &rest = instead[wait];
                if (lines_[wait].nops > 4) rest.push_back("\tNOP\t" + std::to_string(lines_[wait].nops - 4));
            }
            c += 4;
        }
        if (instead.empty()) return std::string();
        std::string out;
        for (std::size_t i = 0; i < n; i++) {
            std::map<std::size_t, std::vector<std::string> >::const_iterator p = instead.find(i);
            if (p == instead.end()) { out += lines_[i].l.raw + "\n"; continue; }
            for (std::size_t k = 0; k < p->second.size(); k++) out += p->second[k] + "\n";
        }
        return out;
    }

    // **(c90 1.34) The test after a scan is made in the scan's last turn.** The way out of the six-cycle scan above
    // runs its four empty cycles and its test once more, and only then what follows - where that is a test and its
    // branch, seven cycles more before either way is under way:
    //
    //          CMPGT   A3, A5, A1                          CMPGT   A3, A5, A1
    //      ||  ADD     -4, A10, A21                    ||  ADD     -4, A10, A21
    //      L$q:                                        ||  MVK     0, B1
    //          [A1] B  L$q                             L$q:
    //      ||  [A1] LDW *+A21[A6], A3                      [A1] B  L$q
    //      ||  [A1] ADD -1, A6, A6                     ||  [A1] LDW *+A21[A6], A3
    //          NOP     4                               ||  [A1] ADD -1, A6, A6
    //          CMPGT   A3, A5, A1                          [!A1] CMPGT A7, A6, B1
    //          CMPGT   A7, A6, A1                          [B1] B  M
    //          [A1] B  M                                   NOP     2
    //          [!A1] LDW *+A10[A7], A16                    CMPGT   A3, A5, A1
    //          ...                                         [!B1] LDW *+A10[A7], A16
    //                                                      ...
    //
    // The second test goes into the first empty cycle under the scan's predicate the other way, into a predicate
    // register the function names nowhere, set before the scan to the answer that does not branch: a turn that goes
    // round leaves it so, and the branch in the second cycle is taken by the last turn alone. The branch's old slots
    // stay where they were, as plain text - each line of them under the way that is not taken, so that the way that
    // is taken, now three cycles sooner past them, loses nothing - and they, and what follows as far as the old
    // register is written again, read the new one. The old one is read by nothing else: not at the target before it
    // is written there, with no branch between. Nothing issued before the scan is under way at its test (as above).
    std::string exitTests() {
        const std::size_t n = lines_.size();
        // (the registers the text names, listed when a place is found that needs a free one - few texts have one)
        std::set<std::string> namedList;
        bool namedMade = false;
        auto named = [&]() -> std::set<std::string> & {
            if (namedMade) return namedList;
            namedMade = true;
            for (std::size_t i = 0; i < n; i++) {
                const std::string &raw = lines_[i].l.raw;
                for (std::size_t a = 0; a < raw.size(); ) {
                    if (!nameChar(raw[a])) { a++; continue; }
                    std::size_t b = a;
                    while (b < raw.size() && nameChar(raw[b])) b++;
                    if (raw[a] == 'A' || raw[a] == 'B') namedList.insert(raw.substr(a, b - a));
                    a = b;
                }
            }
            return namedList;
        };
        auto referenced = [this](const std::string &name) { return jumpers_.count(name) || unknown_.count(name) || returns_.count(name); };
        auto word = [](const std::string &raw, const std::string &reg) {
            for (std::size_t a = raw.find(reg); a != std::string::npos; a = raw.find(reg, a + 1))
                if ((a == 0 || !nameChar(raw[a - 1])) && (a + reg.size() == raw.size() || !nameChar(raw[a + reg.size()]))) return true;
            return false;
        };
        std::map<std::size_t, std::vector<std::string> > instead;
        std::map<std::size_t, std::string> after;
        for (std::size_t q = 3; q + 8 < n; q++) {
            const SlotLine &lab = lines_[q];
            if (!lab.label || lab.name.find("$q") == std::string::npos || unknown_.count(lab.name) || returns_.count(lab.name)) continue;
            std::map<std::string, std::vector<std::size_t> >::const_iterator own = jumpers_.find(lab.name);
            if (own == jumpers_.end() || own->second.size() != 1 || own->second[0] != q + 1) continue;
            const SlotLine &br = lines_[q + 1], &nop = lines_[q + 4], &again = lines_[q + 5];
            if (br.par || br.nops || br.barrier || br.l.pred.empty() || !lines_[q + 2].par || !lines_[q + 3].par || lines_[q + 2].l.pred != br.l.pred || lines_[q + 3].l.pred != br.l.pred) continue;
            if (nop.par || nop.branch || nop.nops != 4 || again.par || lines_[q + 6].par || !again.l.instr || again.l.mnem.compare(0, 3, "CMP") != 0 || !again.l.pred.empty() || again.l.ops.size() != 3) continue;
            const std::string pred = br.l.pred, P = pred[0] == '!' ? pred.substr(1) : pred, inv = pred[0] == '!' ? P : "!" + P;
            if (again.l.ops[2] != P) continue;
            // the scan's own test and the base's step before it: the packet the new register is set in
            const SlotLine &t0 = lines_[q - 2], &t1 = lines_[q - 1];
            if (t0.par || !t1.par || t0.l.raw != again.l.raw || t1.l.mnem != "ADD" || !t1.l.pred.empty() || t1.l.ops.size() != 3) continue;
            // what follows: labels nothing names, a test alone, its branch alone, the five slots
            std::size_t f = q + 6;
            bool lone = true;
            for (; f < n && lines_[f].label; f++) if (referenced(lines_[f].name)) lone = false;
            if (!lone || f + 2 >= n) continue;
            const std::size_t pe = packetEnd(f + 1);
            std::size_t bj = f + 1;
            while (bj < pe && !lines_[bj].branch) bj++;
            const SlotLine &cmp = lines_[f], &jump = lines_[bj];
            if (!cmp.l.instr || cmp.par || lines_[f + 1].par || cmp.l.mnem.compare(0, 3, "CMP") != 0 || !cmp.l.pred.empty() || cmp.delay != 0 || cmp.l.ops.size() != 3) continue;
            const std::string &X = cmp.l.ops[0], &Y = cmp.l.ops[1], &P2 = cmp.l.ops[2];
            if (!c6x::bitOf(P2) || X == P || Y == P || X == P2 || Y == P2) continue;
            if (!jump.branch || jump.barrier || jump.nops || jump.name.empty() || !at_.count(jump.name) || inSlots_[f] || inSlots_[bj]) continue;
            if (jump.l.pred != P2 && jump.l.pred != "!" + P2) continue;
            const bool onTrue = jump.l.pred == P2;
            const std::string stay = onTrue ? "!" + P2 : P2;
            std::size_t end;
            if (!slotsEnd(bj, end)) continue;
            std::string R;
            static const char *const cand[] = { "B0", "B1", "B2", "A0", "A2", "A1" };
            // (a compare's answer is on its first register's side: one of the two may cross, not both)
            const char side = c6x::bitOf(X) ? X[0] : c6x::bitOf(Y) ? Y[0] : 0;
            for (std::size_t k = 0; k < 6 && R.empty() && side; k++) if (!named().count(cand[k]) && cand[k][0] == side) R = cand[k];
            if (R.empty()) continue;
            // the slots, and the text after them to where the old register is written again
            std::map<std::size_t, std::string> respelt;
            bool fine = true;
            auto respell = [&](std::size_t k) {
                const SlotLine &s = lines_[k];
                std::string raw = s.l.raw;
                if (s.l.pred == P2 || s.l.pred == "!" + P2) {
                    const std::string was = "[" + s.l.pred + "]", now = s.l.pred == P2 ? "[" + R + "]" : "[!" + R + "]";
                    const std::size_t at = raw.find(was);
                    if (at == std::string::npos) return false;
                    raw.replace(at, was.size(), now);
                    respelt[k] = raw;
                }
                return !word(raw, P2) || (s.l.pred.empty() && writes(s.l, P2) && [&] { std::vector<std::string> r, w; c6x::readsAndWrites(s.l, r, w); return !c6x::has(r, P2); }());
            };
            // (what shares the branch's packet goes with it, where it is under the branch's own predicate: a turn that
            // goes round does none of it)
            for (std::size_t k = f + 1; k <= pe && fine; k++) {
                const SlotLine &s = lines_[k];
                if (k == bj) continue;
                if (!s.l.instr || s.nops || s.branch || s.barrier || s.l.pred != jump.l.pred || writes(s.l, P2) || !respell(k)) fine = false;
            }
            for (std::size_t k = pe + 1; k <= end && fine; k++) {
                const SlotLine &s = lines_[k];
                if (!s.l.instr || (s.nops && !s.branch)) continue;
                if (s.l.pred != stay || writes(s.l, P2) || !respell(k)) fine = false;
            }
            // From line k to where the old register is written again under no predicate, or to the function's return
            // with its slots (a predicate register is nothing's to keep, and no answer): no other branch on the way.
            // `mine`: what reads it there read this test's answer and is respelt, as far as a label that is come to
            // from elsewhere; past that, and at the target, a reader refuses.
            auto walk = [&](std::size_t k, bool mine) {
                bool leaving = false;
                std::size_t last = 0;
                for (int seen = 0; k < n && seen < 60; seen++) {
                    if (lines_[k].label) { if (referenced(lines_[k].name)) mine = false; k++; continue; }
                    if (!lines_[k].l.instr) return false;
                    const std::size_t e = packetEnd(k);
                    bool wrote = false;
                    for (std::size_t j = k; j <= e; j++) {
                        const SlotLine &s = lines_[j];
                        if (s.barrier) return false;
                        if (s.branch) {
                            if (!s.back || leaving || !s.l.pred.empty() || !slotsEnd(j, last)) return false;
                            leaving = true;
                            continue;
                        }
                        if (s.nops) continue;
                        if (writes(s.l, P2)) { if (!s.l.pred.empty()) return false; wrote = true; }
                        if (mine) { if (!respell(j)) return false; }
                        else { std::vector<std::string> r, w; c6x::readsAndWrites(s.l, r, w); if (c6x::has(r, P2)) return false; }
                    }
                    if (wrote) return !leaving;
                    if (leaving && e >= last) return true;
                    k = e + 1;
                }
                return false;
            };
            if (!fine || !walk(end + 1, true) || !walk(at_[jump.name], false)) continue;
            exact_ = true; slack_ = 5; work_ = 0; ok_ = true; seen_.clear(); pred_.clear();
            back(q - 3, 0);
            exact_ = false;
            if (!ok_ || slack_ < 0) continue;
            named().insert(R);
            after[q - 1] = "||\tMVK\t" + std::string(onTrue ? "0" : "1") + ", " + R;
            std::string hop = jump.par ? jump.l.raw.substr(2) : jump.l.raw;
            const std::string was = "[" + jump.l.pred + "]";
            const std::size_t at = hop.find(was);
            if (at == std::string::npos) continue;
            hop.replace(at, was.size(), onTrue ? "[" + R + "]" : "[!" + R + "]");
            std::vector<std::string> &put = instead[q + 4];
            put.push_back("\t[" + inv + "]\t" + cmp.l.mnem + "\t" + X + ", " + Y + ", " + R);
            put.push_back(hop);
            for (std::size_t j = f + 1; j <= pe; j++) {
                if (j == bj) continue;
                put.push_back(lines_[j].par ? respelt[j] : "||" + respelt[j]);
                respelt.erase(j);
                instead[j];
            }
            put.push_back("\tNOP\t2");
            instead[f];
            instead[bj];
            for (std::map<std::size_t, std::string>::const_iterator p = respelt.begin(); p != respelt.end(); ++p) instead[p->first].push_back(p->second);
            q = f + 1;
        }
        if (instead.empty()) return std::string();
        std::string out;
        for (std::size_t i = 0; i < n; i++) {
            std::map<std::size_t, std::vector<std::string> >::const_iterator p = instead.find(i);
            if (p == instead.end()) out += lines_[i].l.raw + "\n";
            else for (std::size_t k = 0; k < p->second.size(); k++) out += p->second[k] + "\n";
            std::map<std::size_t, std::string>::const_iterator a = after.find(i);
            if (a != after.end()) out += a->second + "\n";
        }
        return out;
    }

private:
    static bool nameChar(char c) { return std::isalnum(static_cast<unsigned char>(c)) || c == '_' || c == '$' || c == '.'; }
    void namesIn(const std::string &raw, std::set<std::string> &into) {
        for (std::size_t i = 0; i < raw.size(); ) {
            if (!nameChar(raw[i])) { i++; continue; }
            std::size_t j = i;
            while (j < raw.size() && nameChar(raw[j])) j++;
            const std::string word = raw.substr(i, j - i);
            if (at_.count(word)) into.insert(word);
            i = j;
        }
    }
    std::size_t packetEnd(std::size_t i) const {
        while (i + 1 < lines_.size() && lines_[i + 1].par) i++;
        return i;
    }
    static bool writes(const c6x::Line &l, const std::string &reg) {
        std::vector<std::string> r, w;
        c6x::readsAndWrites(l, r, w);
        return c6x::has(w, reg);
    }
    // The last line of branch i's five slots; false where they hold a label, a branch or do not end with a line.
    bool slotsEnd(std::size_t i, std::size_t &end) const {
        int c = lines_[i].nops;
        end = packetEnd(i);
        if (c > 5) return false;
        while (c < 5) {
            if (++end >= lines_.size()) return false;
            const SlotLine &t = lines_[end];
            if (t.label || t.l.raw.empty()) return false;
            if (!t.l.instr) continue;
            if (t.branch || t.barrier) return false;
            if (!t.par) c += t.nops ? t.nops : 1;
        }
        end = packetEnd(end);
        return c == 5;
    }
    // An instruction issued `dist` cycles before the branch (after it, below zero).
    void look(const SlotLine &s, int dist) {
        if (!s.l.instr || (s.nops && !s.branch)) return;
        if (s.barrier) { ok_ = false; return; }
        if (s.branch) return;       // five slots and more ago where it is before the branch: it has landed
        slack_ = std::min(slack_, dist - s.delay);
        if (!pred_.empty() && writes(s.l, pred_) && dist < s.delay + 1) ok_ = false;
    }
    // Up the text from line i, whose packet is d cycles before the branch. The NOPs that end a branch's slots are no
    // cycles here - a filling may put packets there, of the target for the way that is taken and of what follows for the
    // other - so what is found finished is finished whichever of them are filled.
    void back(std::size_t i, int d) {
        for (;; i--) {
            if (!ok_ || d > 11) return;
            if (++work_ > 4000) { ok_ = false; return; }
            const SlotLine &s = lines_[i];
            if (s.label) {
                if (unknown_.count(s.name)) { ok_ = false; return; }
                if (returns_.count(s.name)) return;         // where a call comes back: see above
                std::map<std::string, std::vector<std::size_t> >::const_iterator j = jumpers_.find(s.name);
                if (j != jumpers_.end()) {
                    for (std::size_t k = 0; k < j->second.size() && ok_; k++) {
                        const std::size_t from = j->second[k];
                        if (!seen_.insert(std::make_pair(from, d)).second) continue;
                        std::size_t end;
                        if (!slotsEnd(from, end)) { ok_ = false; return; }
                        back(end, d);
                    }
                }
            } else if (s.l.instr) {
                if (s.nops && !s.branch) d += slotNop_[i] && !exact_ ? 0 : s.nops;
                else {
                    const int post = postOf(packetHead(i));
                    look(s, d + post);
                    if (!s.par) d += post + 1;
                }
            } else if (s.l.raw.empty()) { ok_ = false; return; }
            if (i == 0) return;                             // the function's first line
        }
    }
    std::size_t packetHead(std::size_t i) const {
        while (i > 0 && lines_[i].par) i--;
        return i;
    }
    // The NOPs of a BNOP in the packet that starts at h: its other instructions were issued that much sooner.
    int postOf(std::size_t h) const {
        for (std::size_t k = h; k <= packetEnd(h); k++) if (lines_[k].branch) return lines_[k].nops == 5 ? 0 : lines_[k].nops;
        return 0;
    }

    std::vector<SlotLine> lines_;
    std::map<std::string, std::size_t> at_;
    std::map<std::string, std::vector<std::size_t> > jumpers_;
    std::set<std::string> unknown_, returns_;
    std::vector<bool> inSlots_, slotNop_;
    std::map<std::string, std::size_t> at0_;        // at_ and slotNop_ as the text gave them (fresh())
    std::vector<bool> slotNop0_;
    const char *mode_ = std::getenv("C90_C6XSLOTS");      // 0: nothing (asked before this); 1: from the target only; 2: no loads moved; 3: no extension; 4: no scans
    std::set<std::pair<std::size_t, int> > seen_;
    std::string pred_;
    int slack_ = 0, work_ = 0;
    bool ok_ = true;
    bool exact_ = false;        // back(): the NOPs that end a branch's slots are counted too - nothing more will be put there
};

}   // namespace

// The scheduled text of one function with its branches' empty slots filled; the text itself where none could be.
static std::string fillBranchSlots(const std::string &text) {
    const char *off = std::getenv("C90_C6XSLOTS");
    if (off && off[0] == '0') return text;
    C6xTimed whole("slots");
    // The text as it stands and the filler that has read it: read again only when a step has changed the text
    // (CPP11_C6XSKIP=slotfresh reads it for every step, as until c90 1.34).
    struct Text {
        std::string now;
        std::unique_ptr<SlotFiller> read;
        const bool again = skipped("slotfresh");
        SlotFiller &filler() {
            if (!read || again) read.reset(new SlotFiller(now)); else read->fresh();
            return *read;
        }
        void take(const std::string &changed) { if (!changed.empty()) { now = changed; read.reset(); } }
    } t;
    t.now = text;
    { C6xTimed lap("slots: dropTests"); t.take(t.filler().dropTests()); }
    if (!(off && off[0] == '2')) { C6xTimed lap("slots: direct"); t.take(t.filler().direct()); }
    const bool extending = !(off && off[0] == '3');
    { C6xTimed lap("slots: run"); t.take(t.filler().run(extending)); }
    if (!extending) return t.now;
    for (int pass = 0; pass < 6; pass++) {
        C6xTimed lap("slots: extend");
        const std::string more = t.filler().extend();
        if (more.empty()) break;
        t.take(more);
    }
    { C6xTimed lap("slots: run again"); t.take(t.filler().run()); }      // what was left for extend(), and not taken
    if (off && off[0] == '4') return t.now;
    { C6xTimed lap("slots: scanLoops"); t.take(t.filler().scanLoops()); }
    if (std::getenv("C90_C6XEXIT")) return t.now;
    { C6xTimed lap("slots: exitTests"); t.take(t.filler().exitTests()); }
    return t.now;
}

// ---- small helpers -------------------------------------------------------
void Tms6747::unsupported(const char *what) {
    std::fprintf(stderr, "codegen: %s is not supported yet by the tms6747 backend\n",
                 what);
    std::exit(1);
}

// A 32-bit constant in two halves: MVKL takes the low 16 (sign extended), MVKH
// the high 16. Works for any A- or B-file register.
void Tms6747::movImm(const char *reg, long long value) {
    long long v = static_cast<int>(value);
    out_ << "\tMVKL\t" << v << ", " << reg << "\n";
    out_ << "\tMVKH\t" << v << ", " << reg << "\n";
}

// A symbol as the assembler sees it. The parser names string literals
// `.L.str.N`, GNU style; a leading dot reads as a directive, so it is dropped:
// `L.str.N` beside the `L.` code labels, tiSpelling respelling the rest.
// A C name that is also a register's - a0 to a31, B0 to B31, any case, as asm6x reads a register - is
// written ||name||, TI's escape for a symbol (cl6x writes every C name so): `int B3(int)` stays a function and
// its object's symbol is B3, as TI's compilers make it.
// Three tests that must stay equal: this one, cpp11's copy (C++Optimize\src\backend\Tms6747.cpp, registerLike) and
// asm6x's reg_name (TI\ASM6x\src\c6x.cpp). A name asm6x comes to read as a register - SP, DP, FP - is added to all three.
static bool registerLike(const std::string &s) {
    if (s.size() < 2 || s.size() > 3 || (s[0] != 'A' && s[0] != 'B' && s[0] != 'a' && s[0] != 'b')) return false;
    for (std::size_t i = 1; i < s.size(); i++) if (!std::isdigit(static_cast<unsigned char>(s[i]))) return false;
    return std::atoi(s.c_str() + 1) <= 31;
}
std::string Tms6747::symName(const std::string &sym) {
    const std::string s = sym[0] == '.' ? sym.substr(1) : sym;
    return registerLike(s) ? "||" + s + "||" : s;
}

// The TI assembler admits no dot inside a name, `$` it does: the finished text
// is respelled once, every dot between two name characters (outside a quoted
// string, a comment, or a number) becoming `$` - `L$return$main`, `f$arr`.
static std::string tiSpelling(const std::string &text) {
    std::string out = text;
    bool quoted = false, comment = false, name = false;
    for (size_t i = 0; i < out.size(); i++) {
        char c = out[i];
        if (c == '\n') { quoted = comment = name = false; continue; }
        if (comment) continue;
        if (quoted) { if (c == '\\') i++; else if (c == '"') quoted = false; continue; }
        if (c == '"') { quoted = true; name = false; continue; }
        if (c == ';') { comment = true; continue; }
        bool word = std::isalnum(static_cast<unsigned char>(c)) || c == '_' || c == '$';
        char next = i + 1 < out.size() ? out[i + 1] : ' ';
        if (c == '.' && name &&
            (std::isalnum(static_cast<unsigned char>(next)) || next == '_' || next == '$'))
            out[i] = '$';
        else if (!word) name = false;
        else if (!name && (std::isalpha(static_cast<unsigned char>(c)) || c == '_')) name = true;
    }
    return out;
}

// The TI assembler takes an undefined name for an error unless it is
// declared: the finished text is read once more, and every name it uses but
// neither defines nor declares - printf, the helpers, the runtime - gets a .ref.
// The end of a name written ||name|| at i, or 0.
static std::size_t quotedAt(const std::string &line, std::size_t i) {
    if (line.compare(i, 2, "||") != 0 || i + 2 >= line.size() || !(std::isalpha(static_cast<unsigned char>(line[i + 2])) || line[i + 2] == '_')) return 0;
    std::size_t j = i + 2;
    while (j < line.size() && (std::isalnum(static_cast<unsigned char>(line[j])) || line[j] == '_' || line[j] == '$')) j++;
    return line.compare(j, 2, "||") == 0 ? j + 2 : 0;
}

static std::string tiExternals(const std::string &text) {
    std::set<std::string> defined, used;
    std::istringstream in(text);
    std::string line;
    while (std::getline(in, line)) {
        size_t cut = line.find(';');
        if (cut != std::string::npos) line.erase(cut);
        size_t first = line.find_first_not_of(" \t");
        if (first == std::string::npos) continue;
        // In a packet (the scheduler's `||`, -O1 and above): an instruction, not a label - as cpp11's reads it.
        if (line.compare(0, 2, "||") == 0 && !quotedAt(line, 0)) { line = "\t" + line.substr(2); first = 1; }
        bool label = first == 0;
        if (line[first] == '[') {                                   // a predicate
            cut = line.find(']', first);
            line = cut == std::string::npos ? std::string() : line.substr(cut + 1);
        }
        std::vector<std::string> words;
        for (size_t i = 0; i < line.size();) {
            char c = line[i];
            if (c == '"') { cut = line.find('"', i + 1); i = cut == std::string::npos ? line.size() : cut + 1; continue; }
            if (std::size_t q = quotedAt(line, i)) { words.push_back(line.substr(i, q - i)); i = q; continue; }   // ||B3||, a symbol
            if (!std::isalnum(static_cast<unsigned char>(c)) && c != '_' && c != '$' && c != '.') { i++; continue; }
            size_t j = i;
            while (j < line.size() && (std::isalnum(static_cast<unsigned char>(line[j])) || line[j] == '_' ||
                                       line[j] == '$' || line[j] == '.')) j++;
            words.push_back(line.substr(i, j - i));
            i = j;
        }
        size_t k = 0;
        if (label && !words.empty()) { defined.insert(words[0]); k = 1; }
        if (k >= words.size()) continue;
        const std::string &m = words[k];
        bool declares = m == ".global" || m == ".weak" || m == ".def" || m == ".ref" || m == ".bss";
        if (declares) { if (k + 1 < words.size()) defined.insert(words[k + 1]); continue; }
        if (m[0] == '.' && m != ".word" && m != ".ulong" && m != ".half") continue;
        for (size_t w = k + 1; w < words.size(); w++) {
            const std::string &t = words[w];
            if (std::isdigit(static_cast<unsigned char>(t[0])) || t[0] == '$') continue;   // a number, an operator
            if (t[0] == '.') continue;                              // a functional unit the scheduler named (.S2)
            if ((t[0] == 'A' || t[0] == 'B') && t.size() <= 3 && t.size() > 1 &&
                std::isdigit(static_cast<unsigned char>(t[1])) && (t.size() == 2 || std::isdigit(static_cast<unsigned char>(t[2]))))
                continue;                                           // a register
            used.insert(t);
        }
    }
    std::string out = text;
    for (const std::string &n : used)
        if (!defined.count(n)) out += "\t.ref\t" + n + "\n";
    return out;
}

// A symbol's address, the same two halves; the assembler and linker fill them.
void Tms6747::movSym(const char *reg, const std::string &sym) {
    out_ << "\tMVKL\t" << symName(sym) << ", " << reg << "\n";
    out_ << "\tMVKH\t" << symName(sym) << ", " << reg << "\n";
}

// dst = base + off. A large offset goes through the scratch register of the
// destination's file so the ADD stays on one side.
void Tms6747::regAdd(const char *base, int off, const char *dst) {
    if (off >= 0 && off <= 31) {
        out_ << "\tADD\t" << base << ", " << off << ", " << dst << "\n";
    } else {
        const char *tmp = dst[0] == 'B' ? "B0" : "A0";
        movImm(tmp, off);
        out_ << "\tADD\t" << base << ", " << tmp << ", " << dst << "\n";
    }
}

// B15 is the stack pointer. Small adjustments use the 5-bit immediate; larger
// ones go through a B-file scratch so the ADD/SUB stays on one register file.
void Tms6747::spAdjust(int delta) {
    if (delta == 0) return;
    stackBytes_ -= delta;
    int m = delta < 0 ? -delta : delta;
    const char *op = delta < 0 ? "SUB" : "ADD";
    if (m <= 31) {
        out_ << "\t" << op << "\tB15, " << m << ", B15\n";
    } else {
        movImm("B0", m);
        out_ << "\t" << op << "\tB15, B0, B15\n";
    }
}

static const int kSaveBytes = 40;   // under A15 whatever is saved, so a local's address does not wait on the body

// dst = A15 - kSaveBytes - off, past the saved registers; the stack
// parameters lie at A15 + 4 on. dst is an A-file register.
void Tms6747::localAddr(int off, const char *dst) {
    off += kSaveBytes;
    if (off >= 0 && off <= 31) {
        out_ << "\tSUB\tA15, " << off << ", " << dst << "\n";
    } else {
        movImm("A0", off);
        out_ << "\tSUB\tA15, A0, " << dst << "\n";
    }
}

// A4 += bytes, for a member's offset.
void Tms6747::addOffset(int bytes) {
    if (bytes == 0) return;
    regAdd("A4", bytes, "A4");
}

// A struct copy, word by word then halfword and byte, each through A3 with
// the addresses formed in A0: the zero-offset forms, like every other access
// here. from and to are A-file registers other than A0 and A3.
void Tms6747::copyBlock(int size, const char *from, const char *to, int align) {
    int off = 0;
    while (off < size) {
        int step = size - off >= 4 ? 4 : size - off >= 2 ? 2 : 1;
        if (step > align) step = align;     // a struct of chars may sit anywhere
        const char *ld = step == 4 ? "LDW" : step == 2 ? "LDH" : "LDB";
        const char *st = step == 4 ? "STW" : step == 2 ? "STH" : "STB";
        regAdd(from, off, "A0");
        out_ << "\t" << ld << "\t*A0, A3\n\tNOP\t4\n";
        regAdd(to, off, "A0");
        out_ << "\t" << st << "\tA3, *A0\n";
        off += step;
    }
}

void Tms6747::push() {
    stackBytes_ += 8;
    out_ << "\tSUB\tB15, 8, B15\n";
    out_ << "\tSTW\tA4, *B15\n";
}
void Tms6747::pop(const char *reg) {
    stackBytes_ -= 8;
    out_ << "\tLDW\t*B15, " << reg << "\n\tNOP\t4\n";
    out_ << "\tADD\tB15, 8, B15\n";
}

// ---- doubles: a register pair, and 8-byte moves through the stack --------
// A double lives in an even:odd pair, its high word in the odd register:
// A5:A4 is the accumulator, A7:A6 the second operand, B5:B4 an argument.
bool Tms6747::isDouble(const Type *t) const {
    return t->isFloating() && t->size(target_) == 8;
}
bool Tms6747::isWide(const Type *t) const {
    return (t->isFloating() || t->isInteger()) && t->size(target_) == 8;
}
std::string Tms6747::pairOf(const char *reg) {
    int n = std::atoi(reg + 1);
    return std::string(1, reg[0]) + std::to_string(n + 1) + ":" + reg;
}
// The value of type t in the accumulator, to and from the stack. A push slot
// is already 8 bytes and B15 stays 8-aligned, which STDW and LDDW need.
void Tms6747::pushValue(const Type *t) {
    if (!isWide(t) && !inPairWide(t)) { push(); return; }
    stackBytes_ += 8;
    out_ << "\tSUB\tB15, 8, B15\n";
    out_ << "\tSTDW\tA5:A4, *B15\n";
}
void Tms6747::popValue(const Type *t, const char *reg) {
    if (!isWide(t) && !inPairWide(t)) { pop(reg); return; }
    stackBytes_ -= 8;
    out_ << "\tLDDW\t*B15, " << pairOf(reg) << "\n\tNOP\t4\n";
    out_ << "\tADD\tB15, 8, B15\n";
}
// The accumulator's value into reg (and its pair for a double).
void Tms6747::moveValue(const Type *t, const char *reg) {
    out_ << "\tMV\tA4, " << reg << "\n";
    if (isWide(t) || inPairWide(t)) out_ << "\tMV\tA5, " << pairOf(reg).substr(0, pairOf(reg).find(':')) << "\n";
}
// A floating constant's bits: one word for a float, two for a double, the
// low word in reg and the high in its pair.
void Tms6747::fpConst(const Type *t, double v, const char *reg) {
    if (isDouble(t)) {
        unsigned long long bits;
        std::memcpy(&bits, &v, sizeof bits);
        movImm(reg, static_cast<long long>(bits & 0xffffffffu));
        std::string hi = pairOf(reg).substr(0, pairOf(reg).find(':'));
        movImm(hi.c_str(), static_cast<long long>(bits >> 32));
    } else {
        float f = static_cast<float>(v);
        unsigned int bits;
        std::memcpy(&bits, &f, sizeof bits);
        movImm(reg, static_cast<long long>(bits));
    }
}

// ---- addresses, loads, stores --------------------------------------------
void Tms6747::genAddr(const Expr &e) {
    if (const Var *v = dynamic_cast<const Var *>(&e)) {
        if (v->isLocal()) { localAddr(v->offset(), "A4"); return; }
        const std::map<std::string, std::string>::const_iterator g = globalReg_.find(v->name());
        if (g != globalReg_.end()) { out_ << "\tMV\t" << g->second << ", A4\n"; return; }   // loaded at the entry (1.30)
        movSym("A4", v->name());    // a global, or a function
        return;
    }
    if (const StrLit *s = dynamic_cast<const StrLit *>(&e)) {
        movSym("A4", s->label());
        return;
    }
    if (const Unary *u = dynamic_cast<const Unary *>(&e)) {
        if (u->op() == '*') { u->operand().accept(*this); return; }
    }
    if (const MemberAccess *m = dynamic_cast<const MemberAccess *>(&e)) {
        if (m->isBitField()) {
            std::fprintf(stderr, "codegen: '%s' is a bit-field and has no address\n",
                         m->name().c_str());
            std::exit(1);
        }
        genAddr(m->object());
        addOffset(m->offset());
        return;
    }
    // A struct-valued call or conditional: its value already is an address.
    if (const Call *c = dynamic_cast<const Call *>(&e)) {
        if (c->type()->isStructOrUnion()) { c->accept(*this); return; }
    }
    if (const Conditional *q = dynamic_cast<const Conditional *>(&e)) {
        if (q->type()->isStructOrUnion()) { q->accept(*this); return; }
    }
    unsupported("this address");
}

void Tms6747::load(const Type *t) {
    if (t->isArray() || t->isStructOrUnion()) return;   // the address is the value
    if (isWide(t)) { out_ << "\tLDDW\t*A4, A5:A4\n\tNOP\t4\n"; return; }
    int sz = t->size(target_);
    bool sign = t->isSigned(target_);
    const char *op = sz == 1 ? (sign ? "LDB" : "LDBU")
                   : sz == 2 ? (sign ? "LDH" : "LDHU")
                             : "LDW";
    out_ << "\t" << op << "\t*A4, A4\n\tNOP\t4\n";
}

void Tms6747::store(const Type *t, const char *addrReg) {
    if (isWide(t)) { out_ << "\tSTDW\tA5:A4, *" << addrReg << "\n"; return; }
    int sz = t->size(target_);
    const char *op = sz == 1 ? "STB" : sz == 2 ? "STH" : "STW";
    out_ << "\t" << op << "\tA4, *" << addrReg << "\n";
}

void Tms6747::narrowInt(const Type *t) {
    int sz = t->size(target_);
    bool sign = t->isSigned(target_);
    if (sz == 1)      out_ << (sign ? "\tEXT\tA4, 24, 24, A4\n" : "\tEXTU\tA4, 24, 24, A4\n");
    else if (sz == 2) out_ << (sign ? "\tEXT\tA4, 16, 16, A4\n" : "\tEXTU\tA4, 16, 16, A4\n");
    // 4 bytes and up: the value already fills the 32-bit register.
}

// ---- Walker hooks --------------------------------------------------------
std::string Tms6747::label(const char *kind, int id) const {
    return labelPrefix_ + kind + std::to_string(id);
}
std::string Tms6747::userLabel(const std::string &name) const {
    return "L." + functionName_ + "." + name;
}
void Tms6747::defineLabel(const std::string &l) { out_ << l << ":\n"; }

// TI's asm statement (1.12): the string as it stands, one line - cl6x's way, so that " SWBP 0", which begins with a
// space, is an instruction and "lab:" a label.
void Tms6747::inlineAsm(const std::string &text) { out_ << text << "\n"; }

// -g: the statement's source position as cl6x spells it (measured, 8.2.2: `.dwpsn file "t.c",line 2,column
// 11,is_stmt,isa 0`), so TI's assembler takes the file as it stands and vm6747 and sim6747 stop on the line.
void Tms6747::emitLoc(int file, int line, int column) {
    const std::vector<std::string> &files = lineSource()->files();
    if (file < 1 || static_cast<std::size_t>(file) > files.size()) return;
    out_ << "\t.dwpsn\tfile \"" << files[static_cast<std::size_t>(file) - 1] << "\",line " << line
         << ",column " << column << ",is_stmt,isa 0\n";
}
void Tms6747::jump(const std::string &l) { out_ << "\tB\t" << l << "\n\tNOP\t5\n"; }

// Only A0-A2 and B0-B2 can predicate a branch, so the truth value is moved into
// A1 first.
void Tms6747::branchIfZero(const std::string &l) {
    out_ << "\tMV\tA4, A1\n\t[!A1]\tB\t" << l << "\n\tNOP\t5\n";
}
void Tms6747::branchIfNotZero(const std::string &l) {
    out_ << "\tMV\tA4, A1\n\t[A1]\tB\t" << l << "\n\tNOP\t5\n";
}
void Tms6747::caseBranch(long long v, const std::string &l) {
    movImm("A0", v);
    out_ << "\tCMPEQ\tA0, A4, A1\n";
    if (wideSwitch_) {                       // both halves, A2 the second predicate
        movImm("A0", v >> 32);
        out_ << "\tCMPEQ\tA0, A5, A2\n\tAND\tA1, A2, A1\n";
    }
    out_ << "\t[A1]\tB\t" << l << "\n\tNOP\t5\n";
}

// The pair by a constant: 32 or more moves a word across, less splices the
// two through A3; 0 is nothing. The right shift fills from the sign or 0.
void Tms6747::shiftPairLeft(int count) {
    if (count == 0) return;
    if (count >= 32) {
        if (count > 32) out_ << "\tSHL\tA4, " << (count - 32) << ", A5\n";
        else            out_ << "\tMV\tA4, A5\n";
        out_ << "\tZERO\tA4\n";
        return;
    }
    out_ << "\tSHL\tA5, " << count << ", A5\n\tSHRU\tA4, " << (32 - count)
         << ", A3\n\tOR\tA5, A3, A5\n\tSHL\tA4, " << count << ", A4\n";
}
void Tms6747::shiftPairRight(int count, bool sign) {
    if (count == 0) return;
    const char *shr = sign ? "SHR" : "SHRU";
    if (count >= 32) {
        if (count > 32) out_ << "\t" << shr << "\tA5, " << (count - 32) << ", A4\n";
        else            out_ << "\tMV\tA5, A4\n";
        if (sign) out_ << "\tSHR\tA5, 31, A5\n";
        else      out_ << "\tZERO\tA5\n";
        return;
    }
    out_ << "\tSHRU\tA4, " << count << ", A4\n\tSHL\tA5, " << (32 - count)
         << ", A3\n\tOR\tA4, A3, A4\n\t" << shr << "\tA5, " << count << ", A5\n";
}
// A4 = (value == 0) ? 1 : 0, for the value of type t in the accumulator. A
// floating zero is compared as a number, so -0.0 is zero and NaN is not.
void Tms6747::isZero(const Type *t) {
    if (isDouble(t)) {
        out_ << "\tZERO\tA7:A6\n\tCMPEQDP\tA5:A4, A7:A6, A4\n\tNOP\t1\n";
    } else if (t->isFloating()) {
        out_ << "\tZERO\tA6\n\tCMPEQSP\tA4, A6, A4\n\tNOP\t1\n";
    } else if (isWide(t)) {
        out_ << "\tOR\tA4, A5, A4\n\tCMPEQ\t0, A4, A4\n";
    } else {
        out_ << "\tCMPEQ\t0, A4, A4\n";
    }
}
void Tms6747::genTruth(const Expr &e) {
    // 1.30, under -O: a comparison of words, && and || and ! are 0 or 1 as they stand
    if (optimize_ > 0) {
        bool truth = false;
        if (const Binary *b = dynamic_cast<const Binary *>(&e)) {
            const BinOp op = b->op();
            if (op == BinOp::LAnd || op == BinOp::LOr) truth = true;
            else if (op == BinOp::Eq || op == BinOp::Ne || op == BinOp::Lt || op == BinOp::Gt || op == BinOp::Le || op == BinOp::Ge)
                truth = b->lhs().type() != nullptr && !b->lhs().type()->isFloating() && !isWide(b->lhs().type());
        } else if (const Unary *u = dynamic_cast<const Unary *>(&e)) {
            truth = u->op() == '!';
        }
        if (truth) { e.accept(*this); return; }
    }
    e.accept(*this);
    isZero(e.type());
    out_ << "\tXOR\t1, A4, A4\n";  // A4 = (value != 0) ? 1 : 0
}

// ---- expressions ---------------------------------------------------------
void Tms6747::visit(const Num &n) {
    if (n.type()->isFloating()) { fpConst(n.type(), static_cast<double>(n.dvalue()), "A4"); return; }
    movImm("A4", n.value());
    if (isWide(n.type())) movImm("A5", n.value() >> 32);
}
void Tms6747::visit(const Var &n) {
    if (const char *r = regFor(n)) {
        out_ << "\tMV\t" << r << ", A4\n";
        if (isWide(n.type())) out_ << "\tMV\t" << hiOf(r) << ", A5\n";     // 1.31: a pair
        return;
    }
    genAddr(n);
    load(n.type());
}

// ---- 1.30: locals in registers -------------------------------------------
const char *Tms6747::regFor(const Expr &e) const {
    if (regOf_.empty()) return nullptr;
    const Var *v = dynamic_cast<const Var *>(&e);
    if (v == nullptr || !v->isLocal()) return nullptr;
    const std::map<int, std::string>::const_iterator it = regOf_.find(v->offset());
    return it == regOf_.end() ? nullptr : it->second.c_str();
}

// **Which locals, and where.** Those LocalScan found used as plain values - never by address - of a word or less: an
// int, a pointer, a float, and a char or short, which the register holds extended as the accumulator would. The most
// used first (a use in a loop counts eight times one outside it). Not in a function that touches volatile storage, is
// variadic, has an asm statement or calls setjmp - there every local stays in memory, as before.
// A function with more than six parameters, or a call that passes more than six arguments, has A10, B10, A12 and B12
// for those arguments, so it keeps to the other registers.
void Tms6747::planRegisters(const Function &fn, bool leaf) {
    regOf_.clear();
    globalReg_.clear();
    varRegs_.clear();
    leafRegs_ = false;
    if (optimize_ <= 0 || fn.touchesVolatile() || fn.isVariadic() || fn.hasAsm()) return;
    LocalScan scan(target_);
    scan.scan(fn);
    if (scan.returnsTwice) return;
    std::vector<const char *> pool;
    static const char *const kLeaf[] = { "A16", "A17", "A18", "A19", "A20", "A21", "A22", "A23",
                                         "B16", "B17", "B18", "B19", "B20", "B21", "B22", "B23" };
    static const char *const kSaved[] = { "A10", "A11", "A12", "A13", "B10", "B11", "B12", "B13" };
    const bool leafPool = leaf && !scan.hasCall;
    if (leafPool) for (const char *r : kLeaf) pool.push_back(r);
    if (fn.params().size() <= 6 && scan.maxArgs <= 6) for (const char *r : kSaved) pool.push_back(r);
    if (pool.empty()) return;

    std::vector<std::pair<long, int> > order;      // (-weight, the local's offset, or -1 - a global's number)
    for (std::map<int, LocalUse>::const_iterator it = scan.slots.begin(); it != scan.slots.end(); ++it) {
        const LocalUse &u = it->second;
        if (u.addressed || u.weight < 2) continue;
        if (u.size != 1 && u.size != 2 && u.size != 4 && u.size != 8) continue;
        if (u.size == 8 && u.pointer) continue;
        order.push_back(std::make_pair(-u.weight, it->first));
    }
    // A global array's address too. (1.30 kept this to -O1: the pipeliner told two arrays apart by the names it saw
    // in the loop's own preheader. 1.31: it reads a register whose one value in the function is a symbol's address
    // as that symbol, so the address is made once, at the entry, at -O2 as well - a store's with it, which the
    // scheduler had left inside the loop.)
    std::vector<std::string> globals;
    for (std::map<std::string, long>::const_iterator it = scan.globalArrays.begin(); it != scan.globalArrays.end(); ++it) {
        if (it->second < 8) continue;
        order.push_back(std::make_pair(-it->second, -1 - static_cast<int>(globals.size())));
        globals.push_back(it->first);
    }
    std::sort(order.begin(), order.end());
    // 1.31: a double or a long long takes an aligned pair - the pool is pairs, the even register first - and a word
    // the free half of a pair already broken, so that pairs are left for those.
    std::vector<bool> taken(pool.size(), false);
    for (std::size_t k = 0; k < order.size(); k++) {
        const bool wide = order[k].second >= 0 && scan.slots[order[k].second].size == 8;
        std::size_t at = pool.size();
        if (wide) {
            for (std::size_t i = 0; i + 1 < pool.size() && at == pool.size(); i += 2) if (!taken[i] && !taken[i + 1]) at = i;
        } else {
            for (std::size_t i = 0; i < pool.size() && at == pool.size(); i++) if (!taken[i] && taken[i ^ 1]) at = i;
            for (std::size_t i = 0; i < pool.size() && at == pool.size(); i++) if (!taken[i]) at = i;
        }
        if (at == pool.size()) continue;
        taken[at] = true;
        varRegs_.insert(pool[at]);
        if (wide) { taken[at + 1] = true; varRegs_.insert(pool[at + 1]); }
        if (order[k].second < 0) globalReg_[globals[static_cast<std::size_t>(-1 - order[k].second)]] = pool[at];
        else                     regOf_[order[k].second] = pool[at];
        if (leafPool && at < sizeof kLeaf / sizeof kLeaf[0]) leafRegs_ = true;
    }
}

// **The register that already holds an expression's value**: a local kept in one, the address of a global array kept
// in one, and either under a conversion that changes no bit - to a word-wide integer or pointer from an integer or
// pointer no wider, since every register holds its value extended to the word.
const char *Tms6747::leafReg(const Expr &e) const {
    if (optimize_ <= 0 || e.type() == nullptr) return nullptr;
    const Expr *x = &e;
    while (const Cast *c = dynamic_cast<const Cast *>(x)) {
        const Type *to = c->type(), *from = c->value().type();
        if (to == nullptr || from == nullptr || to->isFloating() || from->isFloating()) return nullptr;
        if (!(to->isInteger() || to->isPointer()) || to->size(target_) != 4) return nullptr;
        if (from->isArray()) { x = &c->value(); break; }
        if (!(from->isInteger() || from->isPointer()) || from->size(target_) > 4) return nullptr;
        x = &c->value();
    }
    const Var *v = dynamic_cast<const Var *>(x);
    if (v == nullptr || v->type() == nullptr) return nullptr;
    if (v->isLocal()) return v->type()->isArray() || v->type()->isStructOrUnion() || isWide(v->type()) ? nullptr : regFor(*v);
    if (!v->type()->isArray()) return nullptr;
    const std::map<std::string, std::string>::const_iterator g = globalReg_.find(v->name());
    return g == globalReg_.end() ? nullptr : g->second.c_str();
}

// **A 64-bit operand that needs no working out** (1.31): a double or long long local kept in a register pair, or a
// constant - moved or made where the instruction reads it, where it went through a doubleword of the stack.
bool Tms6747::wideLeaf(const Expr &e) const {
    if (optimize_ <= 0 || e.type() == nullptr || !isWide(e.type())) return false;
    if (dynamic_cast<const Num *>(&e) != nullptr) return true;
    return regFor(e) != nullptr;
}
void Tms6747::wideLeafInto(const Expr &e, const char *reg) {
    const std::string hi = hiOf(reg);
    if (const Num *n = dynamic_cast<const Num *>(&e)) {
        if (n->type()->isFloating()) fpConst(n->type(), static_cast<double>(n->dvalue()), reg);
        else { movImm(reg, n->value()); movImm(hi.c_str(), n->value() >> 32); }
        return;
    }
    const char *r = regFor(e);
    out_ << "\tMV\t" << r << ", " << reg << "\n\tMV\t" << hiOf(r) << ", " << hi << "\n";
}

// A value of sixteen bits with its sign, whatever it is at run time: a short, a signed or unsigned char, under the
// conversions to a word-wide integer that keep it, or a constant in that range.
bool Tms6747::sixteenBits(const Expr &e) const {
    if (e.type() == nullptr) return false;
    const Expr *x = &e;
    for (;;) {
        const Type *t = x->type();
        if (t == nullptr || !t->isInteger()) return false;
        const int size = t->size(target_);
        if (size == 1 || (size == 2 && t->isSigned(target_))) return true;
        if (size != 4) return false;
        if (const Num *k = dynamic_cast<const Num *>(x)) return k->value() >= -32768 && k->value() <= 32767 && t->isSigned(target_);
        const Cast *c = dynamic_cast<const Cast *>(x);
        if (c == nullptr) return false;
        // a conversion to a word keeps what it is given: a narrower integer extended by its own sign
        x = &c->value();
    }
}

// An integer constant an instruction or one MVK can carry, under conversions between word-wide integers.
bool Tms6747::smallConst(const Expr &e, long long &v) const {
    if (optimize_ <= 0 || e.type() == nullptr) return false;
    const Expr *x = &e;
    while (const Cast *c = dynamic_cast<const Cast *>(x)) {
        const Type *to = c->type(), *from = c->value().type();
        if (to == nullptr || from == nullptr || !to->isInteger() || !from->isInteger()) return false;
        if (to->size(target_) != 4 || from->size(target_) != 4) return false;
        x = &c->value();
    }
    const Num *n = dynamic_cast<const Num *>(x);
    if (n == nullptr || n->type() == nullptr || !n->type()->isInteger() || n->type()->size(target_) != 4) return false;
    v = n->value();
    return v >= -32768 && v <= 32767;
}

// An address is formed by the registers of one side: the A side here, a B register's value through a copy.
std::string Tms6747::aSide(const char *reg, const char *scratch) {
    if (reg[0] == 'A') return reg;
    out_ << "\tMV\t" << reg << ", " << scratch << "\n";
    return scratch;
}

// **`*(p + i)` as one operand, `*+p[i]`**: the base and the index in registers, the index counted in elements - what
// the processor's addressing does for nothing, where the walker multiplied, added and then loaded. For an access of
// type t through `pointer`, which is `p + i * sizeof t` as the parser built it (or p alone): p and i each a register's
// (leafReg), i a constant up to 31, or one of the two worked out into A4. For a store both are registers' or
// constants, since A4 (and A5) hold the value; the copies a B register needs go through A3 and A6.
bool Tms6747::operandAt(const Expr &pointer, const Type *t, bool store, std::string &operand) {
    if (optimize_ <= 0 || t == nullptr || t->isArray() || t->isStructOrUnion()) return false;
    const int size = isWide(t) ? 8 : t->size(target_);
    if (size != 1 && size != 2 && size != 4 && size != 8) return false;
    const Expr *p = &pointer;
    const Expr *index = nullptr;
    long long k = 0;
    bool constant = false;
    const Binary *b = dynamic_cast<const Binary *>(p);
    if (b != nullptr && b->op() == BinOp::Add && b->lhs().type() != nullptr && b->lhs().type()->isPointer()) {
        const Binary *mul = dynamic_cast<const Binary *>(&b->rhs());
        const Num *stride = mul != nullptr && mul->op() == BinOp::Mul ? dynamic_cast<const Num *>(&mul->rhs()) : nullptr;
        if (stride == nullptr || stride->value() != size) return false;
        if (mul->lhs().type() == nullptr || mul->lhs().type()->size(target_) != 4 || !mul->lhs().type()->isInteger()) return false;
        if (smallConst(mul->lhs(), k)) { if (k < 0 || k > 31) return false; constant = true; }
        else index = &mul->lhs();
        p = &b->lhs();
    }
    const char *baseReg = leafReg(*p);
    const char *indexReg = index != nullptr ? leafReg(*index) : nullptr;
    const bool indexDone = index == nullptr || indexReg != nullptr;
    if (baseReg == nullptr && !indexDone) return false;           // two things to work out: the long way
    if (store && (baseReg == nullptr || !indexDone)) return false;
    if (baseReg == nullptr && index == nullptr && !constant) return false;   // `*p`, p worked out: nothing gained
    std::string base, at;
    if (baseReg == nullptr) {
        p->accept(*this);                       // the pointer into A4, the index a register's or a constant
        base = "A4";
        if (indexReg != nullptr) at = aSide(indexReg, "A6");
    } else if (!indexDone) {
        index->accept(*this);                   // the index into A4, the pointer a register's
        at = "A4";
        base = aSide(baseReg, "A3");
    } else {
        base = aSide(baseReg, "A3");
        if (indexReg != nullptr) at = aSide(indexReg, "A6");
    }
    if (index == nullptr) operand = constant && k != 0 ? "*+" + base + "[" + std::to_string(k) + "]" : "*" + base;
    else                  operand = "*+" + base + "[" + at + "]";
    return true;
}

void Tms6747::loadAt(const Type *t, const std::string &operand) {
    if (isWide(t)) { out_ << "\tLDDW\t" << operand << ", A5:A4\n\tNOP\t4\n"; return; }
    const int sz = t->size(target_);
    const bool sign = t->isSigned(target_);
    const char *op = sz == 1 ? (sign ? "LDB" : "LDBU") : sz == 2 ? (sign ? "LDH" : "LDHU") : "LDW";
    out_ << "\t" << op << "\t" << operand << ", A4\n\tNOP\t4\n";
}

// ---- bit-fields ----------------------------------------------------------
// A bit-field lives in a storage unit at the member's offset, width bits from bitOffset up.
// EXT/EXTU do the read in one instruction: shift the field to the top of the word, then shift
// it back down. The write clears the field in the unit with CLR, masks and shifts the new value into place, ORs, and stores the unit.
void Tms6747::bitFieldUnitAddr(const MemberAccess &m) {
    genAddr(m.object());
    addOffset(m.offset());
}
void Tms6747::bitFieldExtract(const MemberAccess &m) {    // unit in A4 -> field
    // A 64-bit unit is the pair A5:A4: the field goes to the top and back.
    if (isWide(m.type())) {
        shiftPairLeft(64 - m.bitOffset() - m.width());
        shiftPairRight(64 - m.width(), m.type()->isSigned(target_));
        return;
    }
    int left = 32 - m.bitOffset() - m.width();
    int right = 32 - m.width();
    out_ << (m.type()->isSigned(target_) ? "\tEXT\tA4, " : "\tEXTU\tA4, ")
         << left << ", " << right << ", A4\n";
}
void Tms6747::bitFieldInsert(const MemberAccess &m) {     // value A4 -> *A6
    int low = m.bitOffset(), high = m.bitOffset() + m.width() - 1;
    if (isWide(m.type())) {
        // The value A5:A4 is masked to its width and moved into place while
        // it is still the pair, then held in A9:A8 (no call intervenes) as
        // the unit is loaded, cleared a half at a time, and merged.
        shiftPairLeft(64 - m.width());
        shiftPairRight(64 - m.width() - low, false);
        out_ << "\tMV\tA4, A8\n\tMV\tA5, A9\n\tMV\tA6, A4\n";
        load(m.type());
        if (low <= 31) out_ << "\tCLR\tA4, " << low << ", " << (high < 31 ? high : 31) << ", A4\n";
        if (high >= 32) out_ << "\tCLR\tA5, " << (low > 32 ? low - 32 : 0) << ", " << (high - 32) << ", A5\n";
        out_ << "\tOR\tA4, A8, A4\n\tOR\tA5, A9, A5\n";
        store(m.type(), "A6");
        bitFieldExtract(m);
        return;
    }
    out_ << "\tMV\tA4, A3\n";                               // A3 = the value
    out_ << "\tMV\tA6, A4\n";
    load(m.type());                                          // A4 = the unit
    out_ << "\tCLR\tA4, " << low << ", " << high << ", A4\n";
    out_ << "\tEXTU\tA3, " << (32 - m.width()) << ", " << (32 - m.width())
         << ", A3\n";                                       // the low width bits
    if (low != 0) out_ << "\tSHL\tA3, " << low << ", A3\n";
    out_ << "\tOR\tA4, A3, A4\n";
    store(m.type(), "A6");
    bitFieldExtract(m);                     // the expression's value: the field
}

void Tms6747::visit(const Assign &n) {
    const MemberAccess *bf = dynamic_cast<const MemberAccess *>(&n.target());
    if (bf != nullptr && !bf->isBitField()) bf = nullptr;

    // A struct's value is its address, one word; a long long or a double is
    // the pair A5:A4, and both words are kept - the address may use A5.
    const bool byAddress = n.type()->isStructOrUnion();
    // 1.30: to a local in a register, and through an address that is registers
    if (const char *r = regFor(n.target())) {
        n.value().accept(*this);
        if (isWide(n.target().type())) { out_ << "\tMV\tA4, " << r << "\n\tMV\tA5, " << hiOf(r) << "\n"; return; }
        if (!n.target().type()->isFloating()) narrowInt(n.target().type());
        out_ << "\tMV\tA4, " << r << "\n";
        return;
    }
    if (optimize_ > 0 && bf == nullptr && !byAddress) {
        const Unary *u = dynamic_cast<const Unary *>(&n.target());
        if (u != nullptr && u->op() == '*') {
            // whether it will do, before anything is written: both parts registers' or constants
            const Expr *p = &u->operand();
            const Binary *b = dynamic_cast<const Binary *>(p);
            bool plain = false;
            if (b != nullptr && b->op() == BinOp::Add && b->lhs().type() != nullptr && b->lhs().type()->isPointer()) {
                const Binary *mul = dynamic_cast<const Binary *>(&b->rhs());
                long long k = 0;
                plain = leafReg(b->lhs()) != nullptr && mul != nullptr && mul->op() == BinOp::Mul &&
                        (leafReg(mul->lhs()) != nullptr || smallConst(mul->lhs(), k));
            } else {
                plain = leafReg(*p) != nullptr;
            }
            if (plain) {
                n.value().accept(*this);
                std::string at;
                if (operandAt(*p, n.type(), true, at)) {
                    if (isWide(n.type())) out_ << "\tSTDW\tA5:A4, " << at << "\n";
                    else {
                        const int sz = n.type()->size(target_);
                        out_ << "\t" << (sz == 1 ? "STB" : sz == 2 ? "STH" : "STW") << "\tA4, " << at << "\n";
                    }
                    return;
                }
                // not after all (a stride that is not the element's): the value is in A4, the long way from there
                pushValue(n.type());
                genAddr(n.target());
                out_ << "\tMV\tA4, A6\n";
                popValue(n.type(), "A4");
                store(n.type(), "A6");
                return;
            }
        }
    }
    n.value().accept(*this);        // A4 = value (a struct's is its address)
    if (byAddress) push(); else pushValue(n.type());    // save the value
    if (bf) bitFieldUnitAddr(*bf);  // A4 = the unit's address
    else    genAddr(n.target());    // A4 = address
    out_ << "\tMV\tA4, A6\n";        // A6 = address
    if (byAddress) pop("A4"); else popValue(n.type(), "A4");   // A5:A4 = value again
    if (bf) { bitFieldInsert(*bf); return; }
    if (n.type()->isStructOrUnion()) {
        copyBlock(n.type()->size(target_), "A4", "A6", n.type()->align(target_));
        out_ << "\tMV\tA6, A4\n";    // the result: the target, by address
        return;
    }
    store(n.type(), "A6");           // *A6 = A4 ; A4 stays the value (the result)
}

void Tms6747::visit(const Unary &n) {
    switch (n.op()) {
    case '+': n.operand().accept(*this); return;
    case '-':
        n.operand().accept(*this);
        if (n.type()->isFloating()) {
            // Flip the sign bit, which is right for -0.0 and NaN where 0 - x
            // would not be. The bit is in the high word of a double.
            movImm("A0", 0x80000000LL);
            out_ << "\tXOR\t" << (isDouble(n.type()) ? "A5, A0, A5" : "A4, A0, A4") << "\n";
            return;
        }
        if (isWide(n.type())) {
            // -x = ~x + 1: the low word negates, the high word inverts and
            // takes the carry, which is there exactly when the low word was 0.
            out_ << "\tCMPEQ\t0, A4, A0\n\tNEG\tA4, A4\n\tNOT\tA5, A5\n\tADD\tA5, A0, A5\n";
            return;
        }
        out_ << "\tNEG\tA4, A4\n";
        return;
    case '~':
        n.operand().accept(*this);
        out_ << "\tNOT\tA4, A4\n";
        if (isWide(n.type())) out_ << "\tNOT\tA5, A5\n";
        return;
    case '!':
        n.operand().accept(*this);
        isZero(n.operand().type());
        return;
    case '&': genAddr(n.operand()); return;
    case '*': {
        std::string at;
        if (operandAt(n.operand(), n.type(), false, at)) { loadAt(n.type(), at); return; }
        n.operand().accept(*this);
        load(n.type());
        return;
    }
    default:  unsupported("this unary operator");
    }
}

void Tms6747::visit(const Binary &n) {
    if (n.op() == BinOp::LAnd || n.op() == BinOp::LOr) {
        int id = nextLabel();
        std::string sc = label("shortcut", id);
        bool isAnd = n.op() == BinOp::LAnd;
        genTruth(n.lhs());
        out_ << "\tMV\tA4, A1\n\t[" << (isAnd ? "!" : "") << "A1]\tB\t" << sc
             << "\n\tNOP\t5\n";
        genTruth(n.rhs());
        defineLabel(sc);
        return;
    }

    const Type *ot = n.lhs().type();        // the operands' common type
    const char *rhs = "A6";                 // where the right operand is
    // 1.30: an operand that is a register's value or a constant is moved, not pushed and popped - and a constant
    // the instruction can carry is written in it
    long long k = 0;
    bool constant = false;
    const char *leaf = nullptr;
    if (optimize_ > 0 && !isWide(ot) && ((leaf = leafReg(n.rhs())) != nullptr || (!ot->isFloating() && (constant = smallConst(n.rhs(), k))))) {
        n.lhs().accept(*this);
        const bool sign = !ot->isFloating() && ot->isSigned(target_);
        if (constant) {
            const bool five = k >= -16 && k <= 15;
            switch (n.op()) {
            case BinOp::Add: if (five) { out_ << "\tADD\t" << k << ", A4, A4\n"; narrowInt(n.type()); return; } break;
            case BinOp::Sub: if (k >= -15 && k <= 16) { out_ << "\tADD\t" << -k << ", A4, A4\n"; narrowInt(n.type()); return; } break;
            case BinOp::Mul:
                if (k > 0 && (k & (k - 1)) == 0) {
                    int s = 0;
                    while ((1LL << s) != k) s++;
                    if (s > 0) out_ << "\tSHL\tA4, " << s << ", A4\n";
                    narrowInt(n.type());
                    return;
                }
                break;
            // by a power of two: a shift and no call of the helper - the dividend made right first where it may be
            // negative, since C divides toward zero
            case BinOp::Div:
                if (k > 1 && (k & (k - 1)) == 0) {
                    int s = 0;
                    while ((1LL << s) != k) s++;
                    if (!sign) out_ << "\tSHRU\tA4, " << s << ", A4\n";
                    else out_ << "\tSHR\tA4, 31, A6\n\tSHRU\tA6, " << (32 - s) << ", A6\n\tADD\tA4, A6, A4\n\tSHR\tA4, " << s << ", A4\n";
                    narrowInt(n.type());
                    return;
                }
                break;
            case BinOp::Mod:
                if (!sign && k > 1 && (k & (k - 1)) == 0) {
                    int s = 0;
                    while ((1LL << s) != k) s++;
                    out_ << "\tEXTU\tA4, " << (32 - s) << ", " << (32 - s) << ", A4\n";
                    narrowInt(n.type());
                    return;
                }
                break;
            case BinOp::Shl: if (k >= 0 && k <= 31) { out_ << "\tSHL\tA4, " << k << ", A4\n"; narrowInt(n.type()); return; } break;
            case BinOp::Shr: if (k >= 0 && k <= 31) { out_ << (sign ? "\tSHR\tA4, " : "\tSHRU\tA4, ") << k << ", A4\n"; narrowInt(n.type()); return; } break;
            case BinOp::Eq: if (five) { out_ << "\tCMPEQ\t" << k << ", A4, A4\n"; return; } break;
            case BinOp::Ne: if (five) { out_ << "\tCMPEQ\t" << k << ", A4, A4\n\tXOR\t1, A4, A4\n"; return; } break;
            // `CMPGT k, A4` is k > A4
            case BinOp::Lt: if (five && sign) { out_ << "\tCMPGT\t" << k << ", A4, A4\n"; return; } break;
            case BinOp::Gt: if (five && sign) { out_ << "\tCMPLT\t" << k << ", A4, A4\n"; return; } break;
            case BinOp::Le: if (five && sign) { out_ << "\tCMPLT\t" << k << ", A4, A4\n\tXOR\t1, A4, A4\n"; return; } break;
            case BinOp::Ge: if (five && sign) { out_ << "\tCMPGT\t" << k << ", A4, A4\n\tXOR\t1, A4, A4\n"; return; } break;
            default: break;
            }
            // 1.34: a comparison's constant in a register of its own (A30: no argument, saved by no one, named nowhere
            // else here). In A6, which every other operand passes through, `i < 1024` at a loop's foot could be made
            // and tested only after the body's last use of A6, and the branch waited for it.
            switch (n.op()) {
            case BinOp::Eq: case BinOp::Ne: case BinOp::Lt: case BinOp::Gt: case BinOp::Le: case BinOp::Ge: rhs = "A30"; break;
            default: break;
            }
            movImm(rhs, k);
        } else {
            out_ << "\tMV\t" << leaf << ", A6\n";
        }
    } else if (optimize_ > 0 && !isWide(ot) && ((leaf = leafReg(n.lhs())) != nullptr || (!ot->isFloating() && (constant = smallConst(n.lhs(), k))))) {
        n.rhs().accept(*this);
        out_ << "\tMV\tA4, A6\n";
        if (constant) movImm("A4", k);
        else          out_ << "\tMV\t" << leaf << ", A4\n";
    } else if (optimize_ > 0 && isWide(ot) && wideLeaf(n.rhs())) {     // 1.31: the same for a pair
        n.lhs().accept(*this);
        wideLeafInto(n.rhs(), "A6");
    } else if (optimize_ > 0 && isWide(ot) && wideLeaf(n.lhs())) {
        n.rhs().accept(*this);
        out_ << "\tMV\tA4, A6\n\tMV\tA5, A7\n";
        wideLeafInto(n.lhs(), "A4");
    } else {
    n.lhs().accept(*this);          // A4 = lhs
    // 1.31: across a call in the right operand the left one waits in a saved register, where there is one free
    std::string held;
    if (!heldFree_.empty() && !isWide(ot) && !inPairWide(ot)) {
        LocalScan calls(target_);
        n.rhs().accept(calls);
        if (calls.hasCall && calls.maxArgs <= 6 && !calls.returnsTwice) { held = heldFree_.back(); heldFree_.pop_back(); heldUsed_.insert(held); }
    }
    if (!held.empty()) out_ << "\tMV\tA4, " << held << "\n";
    else pushValue(ot);
    n.rhs().accept(*this);          // A4 = rhs
    moveValue(ot, "A6");             // A6 = rhs
    if (!held.empty()) { out_ << "\tMV\t" << held << ", A4\n"; heldFree_.push_back(held); }
    else popValue(ot, "A4");         // A4 = lhs   (now A4=lhs, A6=rhs)
    }

    if (ot->isFloating()) { fpBinary(n, isDouble(ot)); return; }
    if (isWide(ot)) { wideBinary(n); return; }

    bool sign = ot->isSigned(target_);
    switch (n.op()) {
    case BinOp::Add:    out_ << "\tADD\tA4, A6, A4\n";  narrowInt(n.type()); return;
    case BinOp::Sub:    out_ << "\tSUB\tA4, A6, A4\n";  narrowInt(n.type()); return;
    case BinOp::Mul:
        // 1.34: two operands that are shorts or chars under their promotion (or such a constant) are sixteen bits each
        // with their sign, and MPY's product of those is the whole product, two cycles sooner than MPY32's. At -O1 only,
        // for now: at -O2 a pipelined loop gains nothing by it and is two stages shorter, and where its turns then
        // leave some for the loop after it (kernels.c's dot16: 1,024 less 8, by sixes) it is slower, not faster.
        if (optimize_ == 1 && sixteenBits(n.lhs()) && sixteenBits(n.rhs())) out_ << "\tMPY\tA4, " << rhs << ", A4\n\tNOP\t1\n";
        else out_ << "\tMPY32\tA4, " << rhs << ", A4\n\tNOP\t3\n";
        narrowInt(n.type());
        return;
    case BinOp::BitAnd: out_ << "\tAND\tA4, A6, A4\n";  narrowInt(n.type()); return;
    case BinOp::BitOr:  out_ << "\tOR\tA4, A6, A4\n";   narrowInt(n.type()); return;
    case BinOp::BitXor: out_ << "\tXOR\tA4, A6, A4\n";  narrowInt(n.type()); return;
    case BinOp::Shl:    out_ << "\tSHL\tA4, A6, A4\n";  narrowInt(n.type()); return;
    case BinOp::Shr:
        out_ << (sign ? "\tSHR\tA4, A6, A4\n" : "\tSHRU\tA4, A6, A4\n");
        narrowInt(n.type());
        return;
    case BinOp::Div: case BinOp::Mod: {
        // No divide instruction: the EABI's helper does it, taking the dividend in A4 and the
        // divisor in B4 and returning in A4. It is called like any function - an area opened,
        // B3 set - so nothing it may clobber is assumed to survive.
        const char *helper = n.op() == BinOp::Div ? (sign ? "__c6xabi_divi" : "__c6xabi_divu")
                                                  : (sign ? "__c6xabi_remi" : "__c6xabi_remu");
        spAdjust(-8);
        out_ << "\tMV\tA6, B4\n";
        call(helper);
        spAdjust(8);
        narrowInt(n.type());
        return;
    }
    case BinOp::Eq: out_ << "\tCMPEQ\tA4, " << rhs << ", A4\n"; return;
    case BinOp::Ne: out_ << "\tCMPEQ\tA4, " << rhs << ", A4\n\tXOR\t1, A4, A4\n"; return;
    case BinOp::Lt: out_ << (sign ? "\tCMPLT\tA4, " : "\tCMPLTU\tA4, ") << rhs << ", A4\n"; return;
    case BinOp::Gt: out_ << (sign ? "\tCMPGT\tA4, " : "\tCMPGTU\tA4, ") << rhs << ", A4\n"; return;
    case BinOp::Le: // !(lhs > rhs)
        out_ << (sign ? "\tCMPGT\tA4, " : "\tCMPGTU\tA4, ") << rhs << ", A4\n\tXOR\t1, A4, A4\n";
        return;
    case BinOp::Ge: // !(lhs < rhs)
        out_ << (sign ? "\tCMPLT\tA4, " : "\tCMPLTU\tA4, ") << rhs << ", A4\n\tXOR\t1, A4, A4\n";
        return;
    default: unsupported("this binary operator");
    }
}

// The C674x does single and double precision in hardware, each instruction with its own delay slots (C674x data
// sheet: ADDSP/SUBSP/MPYSP 3, ADDDP/SUBDP 6, MPYDP 9, the compares 1); there is no divide, so __c6xabi_divf/divd
// take A4/B4 and A5:A4/B5:B4. Only ==, < and > are compares; <= and >= are two compares ORed, which keeps NaN unordered where !(a > b) would not; != is !(==).
void Tms6747::fpBinary(const Binary &n, bool dp) {
    const char *l = dp ? "A5:A4" : "A4", *r = dp ? "A7:A6" : "A6";
    const char *sfx = dp ? "DP" : "SP";
    auto op3 = [&](const char *mnem, int slots) {
        out_ << "\t" << mnem << sfx << "\t" << l << ", " << r << ", " << l
             << "\n\tNOP\t" << slots << "\n";
    };
    auto cmp = [&](const char *mnem, const char *dst) {
        out_ << "\t" << mnem << sfx << "\t" << l << ", " << r << ", " << dst
             << "\n\tNOP\t1\n";
    };
    switch (n.op()) {
    case BinOp::Add: op3("ADD", dp ? 6 : 3); return;
    case BinOp::Sub: op3("SUB", dp ? 6 : 3); return;
    case BinOp::Mul: op3("MPY", dp ? 9 : 3); return;
    case BinOp::Div:
        spAdjust(-8);
        out_ << "\tMV\tA6, B4\n";
        if (dp) out_ << "\tMV\tA7, B5\n";
        call(dp ? "__c6xabi_divd" : "__c6xabi_divf");
        spAdjust(8);
        return;
    case BinOp::Eq: cmp("CMPEQ", "A4"); return;
    case BinOp::Ne: cmp("CMPEQ", "A4"); out_ << "\tXOR\t1, A4, A4\n"; return;
    case BinOp::Lt: cmp("CMPLT", "A4"); return;
    case BinOp::Gt: cmp("CMPGT", "A4"); return;
    case BinOp::Le: cmp("CMPLT", "A0"); cmp("CMPEQ", "A4"); out_ << "\tOR\tA0, A4, A4\n"; return;
    case BinOp::Ge: cmp("CMPGT", "A0"); cmp("CMPEQ", "A4"); out_ << "\tOR\tA0, A4, A4\n"; return;
    default: unsupported("this floating-point operator");
    }
}

// 64-bit integers, lhs in A5:A4 and rhs in A7:A6, with only 32-bit instructions: a carry or borrow is a CMPLTU of the
// low words, the low product comes from MPY32U's 64-bit result plus the two cross products, division is the EABI's, a
// comparison decides on the high words and falls to the low ones when they tie, and a shift under 32 splices the words while one of 32 or more moves a word across.
void Tms6747::wideBinary(const Binary &n) {
    bool sign = n.lhs().type()->isSigned(target_);
    switch (n.op()) {
    case BinOp::Add:
        out_ << "\tADD\tA4, A6, A4\n\tCMPLTU\tA4, A6, A0\n";   // carry: sum < addend
        out_ << "\tADD\tA5, A7, A5\n\tADD\tA5, A0, A5\n";
        return;
    case BinOp::Sub:
        out_ << "\tCMPLTU\tA4, A6, A0\n\tSUB\tA4, A6, A4\n";   // borrow: lhs < rhs
        out_ << "\tSUB\tA5, A7, A5\n\tSUB\tA5, A0, A5\n";
        return;
    case BinOp::Mul:
        out_ << "\tMPY32U\tA4, A6, A1:A0\n\tNOP\t3\n";       // the full low product
        out_ << "\tMPY32\tA4, A7, A3\n\tNOP\t3\n\tADD\tA1, A3, A1\n";
        out_ << "\tMPY32\tA5, A6, A3\n\tNOP\t3\n\tADD\tA1, A3, A1\n";
        out_ << "\tMV\tA0, A4\n\tMV\tA1, A5\n";
        return;
    case BinOp::Div: case BinOp::Mod: {
        const char *helper = n.op() == BinOp::Div ? (sign ? "__c6xabi_divlli" : "__c6xabi_divull")
                                                  : (sign ? "__c6xabi_remlli" : "__c6xabi_remull");
        spAdjust(-8);
        out_ << "\tMV\tA6, B4\n\tMV\tA7, B5\n";
        call(helper);
        spAdjust(8);
        return;
    }
    case BinOp::BitAnd: out_ << "\tAND\tA4, A6, A4\n\tAND\tA5, A7, A5\n"; return;
    case BinOp::BitOr:  out_ << "\tOR\tA4, A6, A4\n\tOR\tA5, A7, A5\n";   return;
    case BinOp::BitXor: out_ << "\tXOR\tA4, A6, A4\n\tXOR\tA5, A7, A5\n"; return;
    case BinOp::Eq:
        out_ << "\tCMPEQ\tA4, A6, A0\n\tCMPEQ\tA5, A7, A4\n\tAND\tA0, A4, A4\n";
        return;
    case BinOp::Ne:
        out_ << "\tCMPEQ\tA4, A6, A0\n\tCMPEQ\tA5, A7, A4\n\tAND\tA0, A4, A4\n\tXOR\t1, A4, A4\n";
        return;
    case BinOp::Lt: case BinOp::Ge: {
        // lhs < rhs: high < high, or high == high and low <u low.
        out_ << (sign ? "\tCMPLT\tA5, A7, A0\n" : "\tCMPLTU\tA5, A7, A0\n");
        out_ << "\tCMPEQ\tA5, A7, A3\n\tCMPLTU\tA4, A6, A4\n\tAND\tA3, A4, A4\n\tOR\tA0, A4, A4\n";
        if (n.op() == BinOp::Ge) out_ << "\tXOR\t1, A4, A4\n";
        return;
    }
    case BinOp::Gt: case BinOp::Le: {
        out_ << (sign ? "\tCMPGT\tA5, A7, A0\n" : "\tCMPGTU\tA5, A7, A0\n");
        out_ << "\tCMPEQ\tA5, A7, A3\n\tCMPGTU\tA4, A6, A4\n\tAND\tA3, A4, A4\n\tOR\tA0, A4, A4\n";
        if (n.op() == BinOp::Le) out_ << "\tXOR\t1, A4, A4\n";
        return;
    }
    case BinOp::Shl: case BinOp::Shr: {
        // The count is in A6. A shift by 32 or more of a single word gives 0
        // (or the sign), which is what makes the splice right at a count of 0.
        int id = nextLabel();
        std::string big = label("wide", id), done = label("widend", id);
        bool left = n.op() == BinOp::Shl;
        const char *shr = sign ? "SHR" : "SHRU";
        out_ << "\tEXTU\tA6, 26, 26, A6\n";                       // count & 63: AND takes no 6-bit constant
        movImm("A0", 32);
        out_ << "\tCMPLTU\tA6, A0, A1\n\t[!A1]\tB\t" << big << "\n\tNOP\t5\n";
        out_ << "\tSUB\tA0, A6, A0\n";                           // 32 - count
        if (left) {
            out_ << "\tSHL\tA5, A6, A5\n\tSHRU\tA4, A0, A3\n\tOR\tA5, A3, A5\n";
            out_ << "\tSHL\tA4, A6, A4\n";
        } else {
            out_ << "\t" << shr << "\tA5, A6, A3\n\tSHRU\tA4, A6, A4\n\tSHL\tA5, A0, A5\n";
            out_ << "\tOR\tA4, A5, A4\n\tMV\tA3, A5\n";
        }
        jump(done);
        defineLabel(big);
        out_ << "\tSUB\tA6, A0, A0\n";                           // count - 32: A0 is still 32 here
        if (left) out_ << "\tSHL\tA4, A0, A5\n\tZERO\tA4\n";
        else if (sign) out_ << "\tSHR\tA5, A0, A4\n\tSHR\tA5, 31, A5\n";
        else out_ << "\tSHRU\tA5, A0, A4\n\tZERO\tA5\n";
        defineLabel(done);
        return;
    }
    default: unsupported("this 64-bit operator");
    }
}

void Tms6747::visit(const Postfix &n) {
    const Type *t = n.type();
    // 1.30: a local in a register steps where it is; the value is the old one
    if (const char *r = regFor(n.target())) {
        const int step = n.step();
        if (isWide(t)) {                                // 1.31: a pair - the old value stays in A5:A4, the new is made in A7:A6
            const std::string hi = hiOf(r);
            out_ << "\tMV\t" << r << ", A4\n\tMV\t" << hi << ", A5\n";
            if (t->isFloating()) {
                fpConst(t, static_cast<double>(step), "A6");
                out_ << (n.increment() ? "\tADDDP" : "\tSUBDP") << "\tA5:A4, A7:A6, A7:A6\n\tNOP\t6\n";
            } else {
                if (step != 1) unsupported("a 64-bit step other than 1");
                if (n.increment()) out_ << "\tADD\tA4, 1, A6\n\tCMPEQ\t0, A6, A0\n\tADD\tA5, A0, A7\n";
                else               out_ << "\tCMPEQ\t0, A4, A0\n\tSUB\tA4, 1, A6\n\tSUB\tA5, A0, A7\n";
            }
            out_ << "\tMV\tA6, " << r << "\n\tMV\tA7, " << hi << "\n";
            return;
        }
        if (t->isFloating()) {
            fpConst(t, static_cast<double>(step), "A6");
            out_ << "\tMV\t" << r << ", A4\n";
            out_ << (n.increment() ? "\tADDSP" : "\tSUBSP") << "\tA4, A6, A6\n\tNOP\t3\n\tMV\tA6, " << r << "\n";
            return;
        }
        out_ << "\tMV\t" << r << ", A4\n";
        const int sz = t->size(target_);
        const bool sign = t->isSigned(target_);
        if (step >= 0 && step <= 15) out_ << "\tADD\t" << (n.increment() ? step : -step) << ", A4, A6\n";
        else { movImm("A6", step); out_ << (n.increment() ? "\tADD\tA4, A6, A6\n" : "\tSUB\tA4, A6, A6\n"); }
        if (sz == 1)      out_ << (sign ? "\tEXT\tA6, 24, 24, A6\n" : "\tEXTU\tA6, 24, 24, A6\n");
        else if (sz == 2) out_ << (sign ? "\tEXT\tA6, 16, 16, A6\n" : "\tEXTU\tA6, 16, 16, A6\n");
        out_ << "\tMV\tA6, " << r << "\n";
        return;
    }
    genAddr(n.target());            // A4 = address
    push();                         // save address
    load(t);                        // A4 = old value
    pushValue(t);                   // save old value  (stack: top=old, next=addr)
    int step = n.step();
    if (t->isFloating()) {
        bool dp = isDouble(t);
        fpConst(t, static_cast<double>(step), "A6");   // the step, as a number
        out_ << (n.increment() ? "\tADD" : "\tSUB") << (dp ? "DP\tA5:A4, A7:A6, A5:A4" : "SP\tA4, A6, A4")
             << "\n\tNOP\t" << (dp ? 6 : 3) << "\n";
    } else if (isWide(t)) {
        if (step != 1) unsupported("a 64-bit step other than 1");
        if (n.increment()) out_ << "\tADD\tA4, 1, A4\n\tCMPEQ\t0, A4, A0\n\tADD\tA5, A0, A5\n";
        else               out_ << "\tCMPEQ\t0, A4, A0\n\tSUB\tA4, 1, A4\n\tSUB\tA5, A0, A5\n";
    } else {
        if (step >= 0 && step <= 31)
            out_ << (n.increment() ? "\tADD\tA4, " : "\tSUB\tA4, ") << step << ", A4\n";
        else { movImm("A0", step); out_ << (n.increment() ? "\tADD\tA4, A0, A4\n" : "\tSUB\tA4, A0, A4\n"); }
        narrowInt(t);               // A4 = new value
    }
    popValue(t, "A6");              // A6 = old value
    pop("A3");                      // A3 = address
    store(t, "A3");                 // *A3 = new value (A4)
    out_ << "\tMV\tA6, A4\n";        // the expression's value is the old value
    if (isWide(t)) out_ << "\tMV\tA7, A5\n";
}

// A struct of 8 bytes or less
// travels in registers like a scalar of its size - one up to 4 bytes, the
// pair A5:A4 up to 8 - as an argument and as a result: TI's rule, measured.
bool Tms6747::inPair(const Type *t) const {
    return t->isStructOrUnion() && t->size(target_) <= abi_.structReturnLimit;
}
bool Tms6747::inPairWide(const Type *t) const { return inPair(t) && t->size(target_) > 4; }

// A5:A4 from the struct at *A4, and the struct at *A3 from A5:A4, in pieces
// no wider than the struct's alignment: a struct of three chars sits at any
// address, so it goes byte by byte, and nothing reaches past its last byte.
void Tms6747::loadPair(int size, int align) {
    int w = align >= 4 ? 4 : align;
    out_ << "\tMV\tA4, A3\n\tZERO\tA5:A4\n";
    for (int at = 0; at < size; at += w) {
        const char *reg = at < 4 ? "A4" : "A5";
        int shift = (at % 4) * 8;
        std::string base = at == 0 ? "*A3" : "*+A3(" + std::to_string(at) + ")";
        const char *ld = w == 4 ? "LDW" : w == 2 ? "LDHU" : "LDBU";
        if (w == 4) { out_ << "\t" << ld << "\t" << base << ", " << reg << "\n\tNOP\t4\n"; continue; }
        out_ << "\t" << ld << "\t" << base << ", A0\n\tNOP\t4\n";
        if (shift > 0) out_ << "\tSHL\tA0, " << shift << ", A0\n";
        out_ << "\tOR\t" << reg << ", A0, " << reg << "\n";
    }
}

void Tms6747::storePair(int size, int align) {
    int w = align >= 4 ? 4 : align;
    for (int at = 0; at < size; at += w) {
        const char *reg = at < 4 ? "A4" : "A5";
        int shift = (at % 4) * 8;
        std::string base = at == 0 ? "*A3" : "*+A3(" + std::to_string(at) + ")";
        const char *st = w == 4 ? "STW" : w == 2 ? "STH" : "STB";
        if (shift > 0) { out_ << "\tSHRU\t" << reg << ", " << shift << ", A0\n"; reg = "A0"; }
        out_ << "\t" << st << "\t" << reg << ", " << base << "\n";
    }
}

void Tms6747::visit(const Return &n) {
    markLine(n);
    if (n.hasValue()) {
        n.value().accept(*this);    // result in A4
        if (inPair(n.value().type())) {
            loadPair(n.value().type()->size(target_), n.value().type()->align(target_));
        } else if (n.value().type()->isStructOrUnion()) {
            // Copy it to where the caller asked (the pointer it passed in
            // A3, kept in the sret slot) and answer with that address - unless
            // the caller passed none, which TI's callers do for an unused result.
            std::string skip = label("noresult", nextLabel());
            localAddr(sretSlot_, "A6");
            out_ << "\tLDW\t*A6, A6\n\tNOP\t4\n\tMV\tA6, A1\n\t[!A1]\tB\t" << skip << "\n\tNOP\t5\n";
            copyBlock(n.value().type()->size(target_), "A4", "A6", n.value().type()->align(target_));
            defineLabel(skip);
            out_ << "\tMV\tA6, A4\n";
        }
    }
    jump(returnLabel_);
}

// Conversions with a 64-bit integer on one side. Widening is a sign or zero
// fill of A5; narrowing drops it; to and from floating point is the EABI's.
void Tms6747::wideCast(const Type *from, const Type *to) {
    bool fromW = !from->isFloating() && isWide(from);
    bool toW = !to->isFloating() && isWide(to);
    const char *helper = nullptr;
    if (fromW && toW) return;
    if (toW && from->isFloating())
        helper = to->isSigned(target_) ? (isDouble(from) ? "__c6xabi_fixdlli" : "__c6xabi_fixflli")
                                       : (isDouble(from) ? "__c6xabi_fixdull" : "__c6xabi_fixfull");
    else if (fromW && to->isFloating())
        helper = from->isSigned(target_) ? (isDouble(to) ? "__c6xabi_fltllid" : "__c6xabi_fltllif")
                                         : (isDouble(to) ? "__c6xabi_fltulld" : "__c6xabi_fltullf");
    if (helper != nullptr) {
        spAdjust(-8);
        call(helper);
        spAdjust(8);
        return;
    }
    if (toW) out_ << (from->isSigned(target_) ? "\tSHR\tA4, 31, A5\n" : "\tZERO\tA5\n");
    else     narrowInt(to);
}

// **`_alloca(n)`, lowered where it stands** (docs\Runtime_Design.md 9.4). The frame is addressed from A15 and the
// epilogue takes B15 back from A15, so the function's own slots do not move; what is addressed from B15 is what the
// body has pushed or opened for a call being built - every call opens its own area, the word its callee saves A15 in
// at the bottom. B15 moves down by n rounded to 8, those words are copied down with it, and the block is the n bytes
// above them, its top at the frame's floor.
void Tms6747::genAlloca(const Call &n) {
    n.args()[0]->accept(*this);
    out_ << "\tADD\tA4, 7, A4\n\tAND\t-8, A4, A4\n\tMV\tA4, B0\n";
    const int pushed = stackBytes_;
    if (pushed > 0) out_ << "\tMV\tB15, B1\n";
    out_ << "\tSUB\tB15, B0, B15\n";
    if (pushed > 0) {
        out_ << "\tMV\tB15, B2\n";
        for (int k = 0; k < pushed; k += 4)
            out_ << "\tLDW\t*B1, A4\n\tNOP\t4\n\tSTW\tA4, *B2\n\tADD\tB1, 4, B1\n\tADD\tB2, 4, B2\n";
    }
    out_ << "\tMV\tB15, A4\n";
    addOffset(pushed);
}

// A call under the C6000 EABI: arguments left to right into A4, B4, A6, B6, A8, B8, A10, B10,
// A12, B12, the eleventh onward above the reserved word at *B15, B3 built by hand, five NOPs
// after the branch, the result in A4. A variadic callee's last named argument and everything after it go on the stack so va_start can step from one to the next.
// **abs and labs as one ABS**, as cl6x writes them, when optimizing and the unit defines neither: int and long are
// 32 bits here, and ABS of INT_MIN saturates where C leaves it undefined.
bool Tms6747::absInPlace(const Call &n) {
    if (optimize_ <= 0 || n.callee() != nullptr || n.args().size() != 1) return false;
    const Type *a = n.args()[0]->type();
    // fabs of a double is one ABSDP (two cycles) where the call was some thirty: the sign bit cleared, as the library does.
    if (n.name() == "fabs" && defined_.count(n.name()) == 0 && a->isFloating() && a->size(target_) == 8 &&
        n.type()->isFloating() && n.type()->size(target_) == 8) {
        n.args()[0]->accept(*this);
        out_ << "\tABSDP\tA5:A4, A5:A4\n\tNOP\t1\n";
        return true;
    }
    if ((n.name() != "abs" && n.name() != "labs") || defined_.count(n.name()) != 0) return false;
    if (!a->isInteger() || !a->isSigned(target_) || a->size(target_) != 4 || n.type()->size(target_) != 4) return false;
    n.args()[0]->accept(*this);
    out_ << "\tABS\tA4, A4\n";
    return true;
}

// **sqrt in place (c90 1.34).** The library's root is correctly rounded and takes some 390 cycles; a call of sqrt
// - the library's: the unit defines none, one double in, a double out - goes to a routine of the unit's own instead,
// written once after its functions, which answers the same double in 123:
//
//   - a zero, a negative, a denormal, an infinity or a NaN goes on to the library as it came (A5:A4 and B3 are
//     not written before the answer is), so errno and every special answer stay the library's;
//   - the exponent is halved and the mantissa taken as x in [1, 4); a table of 128 bytes, read by the exponent's
//     low bit and the mantissa's top six, gives y = 1/sqrt(x) to one part in 180;
//   - g = x*y and h = y/2 are stepped together three times - twice as g, h *= 1.5 - g*h, then g += g*(0.5 - g*h),
//     the form that keeps g's last places - which leaves g within one unit of its last place of the root, and two
//     at the very most;
//   - the answer is settled in whole numbers. With m the 53 bits of g and X the radicand in m's units squared,
//     r = X - m*m is exact in its low 64 bits (the high ones cancel: g is that near), and the nearest double to
//     the root is m where -m < r <= m, m + 1 where m < r <= 3m + 2, m - 1 where -3m + 2 < r <= -m: a root is
//     never half way between two doubles. Four sums of 64 bits say which - r - 1 - m and r - 1 + m by their
//     signs, r - 1 - 3m and r - 1 + 3m that the step of one is enough - and where it is not, or g left [1, 2),
//     the library answers after all: once in some thousands of calls.
//
// The text is scheduled by hand, a cycle a line, and no pass reads it: every register is the caller's to lose
// (A0-A9, A16-A31, B0-B9, B16-B31), nothing is stored, and where a branch to the library is taken nothing issued
// before it is still under way when it lands. No instruction here is new to c90's text (no RSQRDP, no SUBAH: the assembly
// runners know the ones c90 writes, and the table makes every C6747 and every simulator step alike).
// tests\cases\audit\c6x49h.c compares it with the library's over the cases above.
static std::string sqrtRoutine() {
    return R"asm(	.sect	".const"
c90$sqrt$seed:
	.byte	105, 102, 99, 97, 94, 91, 89, 87, 84, 82, 80, 77, 75, 73, 71, 69
	.byte	67, 65, 63, 61, 59, 57, 55, 54, 52, 50, 48, 47, 45, 44, 42, 40
	.byte	39, 37, 36, 34, 33, 31, 30, 29, 27, 26, 25, 23, 22, 21, 20, 18
	.byte	17, 16, 15, 13, 12, 11, 10, 9, 8, 7, 6, 5, 4, 3, 2, 1
	.byte	254, 250, 246, 243, 239, 235, 232, 228, 225, 222, 219, 215, 212, 209, 206, 203
	.byte	201, 198, 195, 192, 190, 187, 184, 182, 179, 177, 175, 172, 170, 168, 165, 163
	.byte	161, 159, 157, 155, 153, 151, 149, 147, 145, 143, 141, 139, 137, 135, 134, 132
	.byte	130, 128, 127, 125, 123, 122, 120, 119, 117, 116, 114, 113, 111, 110, 108, 107
	.text
	.align	32
c90$sqrt:
	SHRU	A5, 20, B0
||	EXTU	A5, 11, 25, A0
||	ZERO	A6
||	ZERO	B16
	SUB	B0, 1, B1
||	MVK	2046, B2
||	MVKL	c90$sqrt$seed, A3
	CMPLTU	B1, B2, B2
||	MVKH	c90$sqrt$seed, A3
||	ADDK	-1023, B0
	[!B2]	B	.S1	sqrt
||	LDBU	*+A3[A0], A1
||	AND	1, B0, B1
||	CLR	B0, 0, 0, B0
	SHL	B0, 20, B4
||	MVKL	1071644672, A7
||	ZERO	A0
||	MV	A4, A8
	SUB	A5, B4, A9
||	MVKH	1071644672, A7
||	SHR	B0, 1, B0
	MVKL	1070596096, B6
||	MVKL	1073217536, A23
||	ZERO	A22
	MVKH	1070596096, B6
||	MVKH	1073217536, A23
	SHL	A1, 12, A1
||	ADDK	1022, B0
	OR	A7, A1, A1
||	OR	B6, A1, B17
||	SHL	B0, 20, B0
	MPYDP	A9:A8, A1:A0, A17:A16
||	SHL	A4, 20, A29
	[B1]	SHL	A29, 1, A29
	SUB	A29, 1, A29
	NOP	1
	MVK	1023, A3
	NOP	5
	MPYDP	A17:A16, B17:B16, A19:A18
	NOP	9
	SUBDP	A23:A22, A19:A18, A19:A18
	NOP	6
	MPYDP	A17:A16, A19:A18, A17:A16
||	MPYDP	B17:B16, A19:A18, B17:B16
	NOP	9
	MPYDP	A17:A16, B17:B16, A19:A18
	NOP	9
	SUBDP	A23:A22, A19:A18, A19:A18
	NOP	6
	MPYDP	A17:A16, A19:A18, A17:A16
||	MPYDP	B17:B16, A19:A18, B17:B16
	NOP	9
	MPYDP	A17:A16, B17:B16, A19:A18
	NOP	9
	SUBDP	A7:A6, A19:A18, A19:A18
	NOP	6
	MPYDP	A17:A16, A19:A18, A21:A20
	NOP	9
	ADDDP	A17:A16, A21:A20, A17:A16
	NOP	6
	MPY32U	A16, A16, A25:A24
||	SUB	A17, A7, A26
||	SHRU	A17, 20, A2
||	ADD	1, A16, A19
||	MV	A16, B16
||	SHL	A16, 1, B17
	MPY32	B17, A26, B27
||	CMPEQ	A2, A3, A2
||	NOT	A16, A18
||	SUB	A16, 1, A20
||	ADDU	B16, B16, B19:B18
||	MV	A26, B21
	[!A2]	B	.S1	sqrt
||	CMPEQ	0, A19, A0
||	ADD	A26, B0, A21
||	ADDU	B16, B19:B18, B19:B18
||	ADDAH	B21, B21, B20
	CMPEQ	0, A16, A9
||	ADD	B20, B19, B20
||	NOT	B18, B22
	CMPLTU	A24, A16, A1
||	SUB	A29, A25, A30
||	CMPGTU	B18, A24, B1
||	SUB	B20, 1, B24
	CMPGTU	A24, A18, A8
||	SUB	A30, B27, A30
||	ADD	A26, A1, A22
||	CMPLTU	B22, A24, B2
||	ADD	B24, B1, B23
	SUB	A30, A26, A23
||	ADD	A30, A22, A22
||	SUB	B20, A30, B25
||	ADD	B23, A30, B23
||	SUB	2, B2, B26
	CMPLT	A23, A8, A1
||	SHRU	A22, 31, A2
||	CMPLT	B25, B26, B1
||	SHRU	B23, 31, B2
	OR	B1, B2, B0
||	[!A1]	MV	A19, A16
||	[!A1]	ADD	A0, A21, A21
	[B0]	B	.S1	sqrt
||	[!B0]	B	.S2	B3
||	[A2]	MV	A20, A16
||	[A2]	SUB	A21, A9, A21
	[!B0]	MV	A16, A4
||	[!B0]	MV	A21, A5
	NOP	4
)asm";
}

bool Tms6747::sqrtInPlace(const Call &n) const {
    if (optimize_ <= 0 || n.callee() != nullptr || n.args().size() != 1 || n.name() != "sqrt" || defined_.count(n.name()) != 0) return false;
    if (std::getenv("C90_C6XSQRT") != nullptr) return false;
    const Type *a = n.args()[0]->type();
    return a->isFloating() && a->size(target_) == 8 && n.type()->isFloating() && n.type()->size(target_) == 8;
}

void Tms6747::visit(const Call &n) {
    if (n.isAlloca()) { genAlloca(n); return; }
    if (absInPlace(n)) return;
    const std::vector<ExprPtr> &args = n.args();
    bool pair = inPair(n.type());
    bool sret = n.type()->isStructOrUnion() && !pair;

    // A struct argument is passed by the address of a copy: each is copied
    // into the slot the parser gave it first, and the slot's address then
    // stands in for the argument wherever it goes.
    for (std::size_t i = 0; i < args.size(); i++) {
        if (!args[i]->type()->isStructOrUnion()) continue;
        args[i]->accept(*this);               // A4 = the struct's address
        localAddr(n.argSlot(i), "A6");
        copyBlock(args[i]->type()->size(target_), "A4", "A6", args[i]->type()->align(target_));
    }

    std::size_t regCount = static_cast<std::size_t>(abi_.intCount);
    std::size_t inRegs = args.size() < regCount ? args.size() : regCount;
    if (n.isVariadic()) {
        std::size_t named = static_cast<std::size_t>(n.namedArgs());
        std::size_t last = named > 0 ? named - 1 : 0;   // the anchor for va_start
        if (last < inRegs) inRegs = last;
    }
    int onStack = static_cast<int>(args.size() - inRegs);

    // The area under the call: the reserved word, then the stack arguments
    // each where stackArg puts it. Opened even for a call with none, so a
    // value an enclosing expression pushed is not what sits at *B15.
    std::vector<int> at(onStack);
    int end = 4;
    for (int k = 0; k < onStack; k++) at[k] = stackArg(args[inRegs + k]->type(), end);
    int area = align8(end);
    // 1.31: with nothing pushed and no argument on the stack, the word the callee writes is the frame's own lowest
    const bool ownArea = !(fixedCallArea_ && onStack == 0 && stackBytes_ == 0);
    if (ownArea) spAdjust(-area);
    for (int k = 0; k < onStack; k++) {
        genArg(n, inRegs + k);
        regAdd("B15", at[k], "B0");
        out_ << stackArgAccess(args[inRegs + k]->type(), true, "B0");
    }

    if (n.callee() != nullptr) {
        n.callee()->accept(*this);  // the function's address
        push();
    }
    for (std::size_t i = 0; i + 1 < inRegs; i++) {
        genArg(n, i);
        pushValue(args[i]->type());
    }
    if (inRegs > 0) {
        // A double rides in the pair above its register: A5:A4, B5:B4, ...
        genArg(n, inRegs - 1);
        const char *last = abi_.intRegs[inRegs - 1];
        if (std::string(last) != "A4") moveValue(args[inRegs - 1]->type(), last);
        for (std::size_t i = inRegs - 1; i-- > 0; ) popValue(args[i]->type(), abi_.intRegs[i]);
    }
    if (inRegs > 6) usesSavedArgRegs_ = true;  // A10, B10, A12, B12 are callee-saved
    for (std::size_t i = 6; i < inRegs; i++)   // and so are the partners a 64-bit argument writes
        if (isWide(args[i]->type()) || inPairWide(args[i]->type())) usesSavedPairRegs_ = true;
    if (n.callee() != nullptr) pop("B1");
    if (sret) localAddr(n.resultSlot(), "A3");    // where the result goes

    const bool root = sqrtInPlace(n);
    if (root) usesSqrt_ = true;
    call(n.callee() != nullptr ? "B1" : root ? std::string("c90$sqrt") : symName(n.name()));
    if (ownArea) spAdjust(area);
    if (pair) { localAddr(n.resultSlot(), "A3"); storePair(n.type()->size(target_), n.type()->align(target_)); }
    if (sret || pair) localAddr(n.resultSlot(), "A4");    // the value: its address
}

// Where the stack-passed parameters of a function sit, relative to the caller's B15: the same
// layout the Call visit lays them out by, from firstStack_ on. Asking for i == ps.size() gives
// the word past the last parameter, where a variadic function's unnamed arguments begin.
int Tms6747::stackParamOffset(const std::vector<Param> &ps, std::size_t i) {
    int end = 4;
    for (std::size_t k = firstStack_; k < i; k++) stackArg(ps[k].type, end);
    return i < ps.size() ? stackArg(ps[i].type, end) : end;
}
// Where the next stack argument of type t sits, as cl6x places it: a scalar
// at its own alignment in its own size (a char and a short pack), a struct of
// 8 bytes or less in a word or an 8-aligned doubleword, a larger one a word.
int Tms6747::stackArg(const Type *t, int &end) {
    int size, align;
    if (isWide(t) || inPairWide(t)) { size = 8; align = 8; }
    else if (t->isStructOrUnion() || t->isArray()) { size = 4; align = 4; }
    else { size = t->size(target_); align = size; }
    end = (end + align - 1) / align * align;
    const int at = end;
    end += size;
    return at;
}
// The load or store of a stack argument of type t at *reg, in its own size.
std::string Tms6747::stackArgAccess(const Type *t, bool store, const char *reg) {
    if (isWide(t) || inPairWide(t)) return std::string(store ? "\tSTDW\tA5:A4, *" : "\tLDDW\t*") + reg + (store ? "\n" : ", A5:A4\n\tNOP\t4\n");
    int sz = t->isStructOrUnion() || t->isArray() ? 4 : t->size(target_);
    bool sign = !t->isStructOrUnion() && !t->isArray() && t->isSigned(target_);
    const char *op = store ? (sz == 1 ? "STB" : sz == 2 ? "STH" : "STW")
                           : (sz == 1 ? (sign ? "LDB" : "LDBU") : sz == 2 ? (sign ? "LDH" : "LDHU") : "LDW");
    if (store) return std::string("\t") + op + "\tA4, *" + reg + "\n";
    return std::string("\t") + op + "\t*" + reg + ", A4\n\tNOP\t4\n";
}

// Argument i into A4: its value, or for a struct the address of its copy.
void Tms6747::genArg(const Call &n, std::size_t i) {
    const Type *t = n.args()[i]->type();
    if (inPair(t)) { localAddr(n.argSlot(i), "A4"); loadPair(t->size(target_), t->align(target_)); }
    else if (t->isStructOrUnion()) localAddr(n.argSlot(i), "A4");
    else n.args()[i]->accept(*this);
}

// The call itself: the return address into B3, the branch - to a symbol or
// through B1 - and its five delay slots. The caller has opened the area.
void Tms6747::call(const std::string &target) {
    // (c90 1.34) A control register read or written: the one MVC in line, as cl6x writes it, not a call of the
    // routine that holds it (a read of TSCL cost the branch there and back, and its function a saved B3). MVC
    // moves to and from side B alone; B4 is free where a call stands.
    if (target.compare(0, 16, "__cregister_get_") == 0) { out_ << "\tMVC\t" << target.substr(16) << ", B4\n\tMV\tB4, A4\n"; return; }
    if (target.compare(0, 16, "__cregister_set_") == 0) { out_ << "\tMV\tA4, B4\n\tMVC\tB4, " << target.substr(16) << "\n"; return; }
    std::string ret = label("ret", nextLabel());
    movSym("B3", ret);
    out_ << "\tB\t" << target << "\n\tNOP\t5\n";
    defineLabel(ret);
    hasCall_ = true;
}

// A conversion between integers and pointers is a narrowing at most: A4 holds every value sign-
// or zero-extended to the word, so widening is nothing and an array decays to the address it
// already is. Floating-point and 64-bit conversions wait for their types.
void Tms6747::visit(const Cast &n) {
    n.value().accept(*this);
    const Type *from = n.value().type(), *to = n.type();
    if (to->isVoid()) return;
    if (from->isArray() || from->isFunction()) return;   // decay: the address it is
    bool fromF = from->isFloating(), toF = to->isFloating();
    bool fromW = !fromF && isWide(from), toW = !toF && isWide(to);
    if (fromW || toW) { wideCast(from, to); return; }
    if (fromF && toF) {
        // float <-> double; long double is double here.
        bool fromD = isDouble(from), toD = isDouble(to);
        if (fromD && !toD) out_ << "\tDPSP\tA5:A4, A4\n\tNOP\t3\n";   // 3 on the C674x, measured on TI's simulator; 1 was the C67x's and a silent 0
        if (!fromD && toD) out_ << "\tSPDP\tA4, A5:A4\n\tNOP\t1\n";
        return;
    }
    if (!fromF && toF) {
        // Integer to floating: INTSP/INTDP, or their U forms for unsigned.
        const char *u = from->isSigned(target_) ? "" : "U";
        if (isDouble(to)) out_ << "\tINTDP" << u << "\tA4, A5:A4\n\tNOP\t4\n";
        else              out_ << "\tINTSP" << u << "\tA4, A4\n\tNOP\t3\n";
        return;
    }
    if (fromF && !toF) {
        // Floating to integer, truncating toward zero as C says. SPTRUNC and
        // DPTRUNC give a signed word. (c90 1.34) A full unsigned word in line, where the library's routine was
        // called (some 380 cycles of it, a third of the saxpy kernel): under 2^31 the signed word, a negative one
        // made nothing; from 2^31 on the signed word of the value less 2^31 - an exact difference - with the top
        // bit set, which past the range is all ones. The library's answers for every value in range, and its
        // nothing and all ones outside it.
        bool dp = isDouble(from);
        if (to->size(target_) == 4 && !to->isSigned(target_)) {
            if (dp) {
                out_ << "\tZERO\tA6\n\tMVKL\t0x41E00000, A7\n\tMVKH\t0x41E00000, A7\n";
                out_ << "\tCMPLTDP\tA5:A4, A7:A6, A1\n\tNOP\t1\n";
                out_ << "\tSUBDP\tA5:A4, A7:A6, A7:A6\n\tNOP\t6\n";
                out_ << "\tDPTRUNC\tA7:A6, A6\n\tNOP\t3\n";
                out_ << "\tDPTRUNC\tA5:A4, A4\n\tNOP\t3\n";
            } else {
                out_ << "\tMVKL\t0x4F000000, A6\n\tMVKH\t0x4F000000, A6\n";
                out_ << "\tCMPLTSP\tA4, A6, A1\n\tNOP\t1\n";
                out_ << "\tSUBSP\tA4, A6, A6\n\tNOP\t3\n";
                out_ << "\tSPTRUNC\tA6, A6\n\tNOP\t3\n";
                out_ << "\tSPTRUNC\tA4, A4\n\tNOP\t3\n";
            }
            out_ << "\tSET\tA6, 31, 31, A6\n\tSHR\tA4, 31, A0\n\tXOR\t-1, A0, A0\n\tAND\tA4, A0, A4\n\t[!A1]\tMV\tA6, A4\n";
        } else {
            out_ << (dp ? "\tDPTRUNC\tA5:A4, A4" : "\tSPTRUNC\tA4, A4") << "\n\tNOP\t3\n";
        }
        narrowInt(to);
        return;
    }
    narrowInt(to);
}
void Tms6747::visit(const StrLit &n) { genAddr(n); }  // an array: its address
// va_list is a char *: va_start points it at the word past the last named parameter, which the
// caller put on the stack with everything after it; va_arg reads the value there - an 8-byte one
// at the next 8-byte boundary, a struct through the pointer the caller passed - and steps past it.
void Tms6747::visit(const VaStart &n) {
    n.list().accept(*this);                 // A4 = &ap
    regAdd("A15", vaStart_, "A6");
    out_ << "\tSTW\tA6, *A4\n";
}
void Tms6747::visit(const VaArg &n) {
    const Type *t = n.type();
    bool byRef = t->isStructOrUnion() && !inPair(t);
    int slot = isWide(t) || inPairWide(t) ? 8 : 4;
    n.list().accept(*this);                 // A4 = &ap
    out_ << "\tLDW\t*A4, A6\n\tNOP\t4\n";  // A6 = ap
    if (slot == 8) out_ << "\tADD\tA6, 7, A6\n\tCLR\tA6, 0, 2, A6\n";   // round up to 8: AND puts no constant second
    out_ << "\tADD\tA6, " << slot << ", A3\n\tSTW\tA3, *A4\n";   // ap += slot
    out_ << "\tMV\tA6, A4\n";
    if (byRef) { out_ << "\tLDW\t*A4, A4\n\tNOP\t4\n"; return; }  // the struct's address
    load(t);
}
void Tms6747::visit(const Switch &n) {
    const bool outer = wideSwitch_;
    wideSwitch_ = isWide(n.cond().type());
    Walker::visit(n);
    wideSwitch_ = outer;
}

void Tms6747::visit(const MemberAccess &n) {
    if (n.isBitField()) {
        bitFieldUnitAddr(n);
        load(n.type());
        bitFieldExtract(n);
        return;
    }
    genAddr(n);
    load(n.type());
}

// ---- functions and the file ----------------------------------------------
// Initialised data, in TI's directives: .byte, .short and .word (32 bits;
// TI's .long is 32 bits too, so a 64-bit piece is two words, low first), a
// .word of a symbol with its addend for a relocated piece, .space for a gap.
void Tms6747::emitGlobal(const Global &g, Segment seg) {
    int size = g.type->size(target_);
    // The type's own alignment: the x86/arm64 rule that lifts a 16-byte object
    // to 16 is those ABIs', not TI's.
    int align = g.type->align(target_);
    // (c90 1.34) An array of eight bytes or more begins at a multiple of eight: a loop that takes two words or
    // four halves a load (LDDW, STDW - the wide loops of optimizer\c6x) runs so only from such an address.
    if (g.type->isArray() && size >= 8 && align < 8) align = 8;
    if (!g.isStatic) out_ << "\t.global " << symName(g.name) << "\n";

    if (seg == Segment::Bss) {
        out_ << "\t.bss\t" << symName(g.name) << ", " << size << ", " << align << "\n";
        return;
    }
    // **A scalar goes where TI's code can reach it through DP**: `.neardata`
    // or `.rodata`, as cl6x places every scalar; an aggregate stays in
    // `.data`/`.const`, which TI reaches by absolute address (measured).
    const bool scalar = !g.type->isStructOrUnion() && !g.type->isArray();
    const bool constant = seg == Segment::Const || seg == Segment::ConstRelocated;
    if (scalar) out_ << (constant ? "\t.sect\t\".rodata\"\n" : "\t.sect\t\".neardata\", RW\n");
    else        out_ << (constant ? "\t.sect\t\".const\"\n" : "\t.data\n");

    if (align > 1) out_ << "\t.align\t" << align << "\n";
    out_ << symName(g.name) << ":\n";
    int at = 0;
    for (const GlobalPiece &p : g.init) {
        if (p.offset > at) out_ << "\t.space\t" << (p.offset - at) << "\n";
        if (!p.symbol.empty()) {
            if (p.size != 4) unsupported("a relocated piece that is not a word");
            out_ << "\t.word\t" << symName(p.symbol);
            if (p.value > 0) out_ << "+" << p.value;
            else if (p.value < 0) out_ << "-" << -p.value;
            out_ << "\n";
        } else {
            switch (p.size) {
            case 1: out_ << "\t.byte\t" << p.value << "\n"; break;
            case 2: out_ << "\t.short\t" << p.value << "\n"; break;
            case 4: out_ << "\t.word\t" << p.value << "\n"; break;
            case 8: {
                unsigned long long v = static_cast<unsigned long long>(p.value);
                out_ << "\t.word\t" << (v & 0xffffffffu) << "\n";
                out_ << "\t.word\t" << (v >> 32) << "\n";
                break;
            }
            default: unsupported("a data piece of this size");
            }
        }
        at = p.offset + p.size;
    }
    if (at < size) out_ << "\t.space\t" << (size - at) << "\n";
}

// String literals into .const as plain .byte lists - no escape syntax to get wrong, and the same
// form serves wide strings, whose bytes the parser has already laid out - then the globals by
// segment: constants (relocated or not) in .const, initialised data in .data, and the rest as .bss.
void Tms6747::emitData(const Program &program) {
    bool inConst = !program.strings.empty();
    if (inConst) out_ << "\t.sect\t\".const\"\n";
    for (const StringLit &s : program.strings) {
        if (s.width > 1) out_ << "\t.align\t" << s.width << "\n";
        out_ << symName(s.label) << ":\n";
        for (std::size_t i = 0; i < s.bytes.size(); i++) {
            if (i % 16 == 0) out_ << "\t.byte\t";
            out_ << static_cast<int>(static_cast<unsigned char>(s.bytes[i]));
            out_ << ((i + 1 == s.bytes.size() || i % 16 == 15) ? "\n" : ", ");
        }
    }

    const Segment order[] = { Segment::Const, Segment::ConstRelocated, Segment::Data, Segment::Bss };
    for (Segment seg : order)
        for (const Global &g : program.globals)
            if (segmentFor(g) == seg) emitGlobal(g, seg);   // each names its own section
}

// Parameters arrive in the argument registers and, from the eleventh, on the stack above the
// caller's reserved word; each is copied to its own frame slot, so the body sees every parameter
// as a local. Runs after the body has been walked, when the size of the frame link is known.
void Tms6747::emitParams(const Function &fn) {
    const std::vector<Param> &ps = fn.params();
    for (std::size_t i = 0; i < ps.size(); i++) {
        const Type *t = ps[i].type;
        bool byRef = t->isStructOrUnion() && !inPair(t);   // the address of the caller's copy
        if (i < firstStack_) {
            const char *reg = abi_.intRegs[i];
            if (std::string(reg) != "A4") {
                out_ << "\tMV\t" << reg << ", A4\n";
                if (isWide(t) || inPairWide(t)) {
                    std::string hi = pairOf(reg).substr(0, pairOf(reg).find(':'));
                    out_ << "\tMV\t" << hi << ", A5\n";
                }
            }
        } else {
            // The caller's B15 was A15; its stack arguments start one word
            // above that.
            regAdd("A15", stackParamOffset(ps, i), "A0");
            out_ << stackArgAccess(t, false, "A0");
        }
        if (inPair(t)) {
            // The value itself, into the parameter's slot, in its own bytes.
            localAddr(ps[i].offset, "A3");
            storePair(t->size(target_), t->align(target_));
            continue;
        }
        if (byRef) {
            // Through A1, not A6: A6 is the third argument's register, still
            // to be read when an earlier struct parameter is being copied.
            localAddr(ps[i].offset, "A1");
            copyBlock(t->size(target_), "A4", "A1", t->align(target_));
            continue;
        }
        // 1.30: into its register, extended as its type says - a caller with no prototype in sight passed an int
        const std::map<int, std::string>::const_iterator r = regOf_.find(ps[i].offset);
        if (r != regOf_.end()) {
            if (isWide(t)) { out_ << "\tMV\tA4, " << r->second << "\n\tMV\tA5, " << hiOf(r->second.c_str()) << "\n"; continue; }
            if (!t->isFloating()) narrowInt(t);
            out_ << "\tMV\tA4, " << r->second << "\n";
            continue;
        }
        localAddr(ps[i].offset, "A0");
        store(t, "A0");
    }
    // the addresses of the global arrays kept in registers
    for (std::map<std::string, std::string>::const_iterator g = globalReg_.begin(); g != globalReg_.end(); ++g)
        movSym(g->second.c_str(), g->first);
}

// A15 points at the caller's B15 word - the ABI leaves it to the callee -
// and holds the caller's A15 there; the other saved registers sit below it
// in the order TI's unwinder pops them, so its index entry fits this frame.

// In TI's pop order; the position in the list is the word below A15.
std::vector<std::string> Tms6747::savedRegs() const {
    std::vector<std::string> r;
    r.push_back("A15");
    // 1.30: and the ones a local lives in
    // 1.31: and the ones an operand was held in across a call
    if (usesSavedPairRegs_ || varRegs_.count("B13") || heldUsed_.count("B13")) r.push_back("B13");
    if (usesSavedArgRegs_ || varRegs_.count("B12") || heldUsed_.count("B12")) r.push_back("B12");
    if (usesSavedPairRegs_ || varRegs_.count("B11") || heldUsed_.count("B11")) r.push_back("B11");
    if (usesSavedArgRegs_ || varRegs_.count("B10") || heldUsed_.count("B10")) r.push_back("B10");
    if (hasCall_) r.push_back("B3");
    if (usesSavedPairRegs_ || varRegs_.count("A13") || heldUsed_.count("A13")) r.push_back("A13");
    if (usesSavedArgRegs_ || varRegs_.count("A12") || heldUsed_.count("A12")) r.push_back("A12");
    if (usesSavedPairRegs_ || varRegs_.count("A11") || heldUsed_.count("A11")) r.push_back("A11");
    if (usesSavedArgRegs_ || varRegs_.count("A10") || heldUsed_.count("A10")) r.push_back("A10");
    return r;
}

// **1.31: an operand held across a call.** `fib(n - 1) + fib(n - 2)` pushed the first result, called, and popped it:
// a store, a load and its four cycles. The saved registers planRegisters left free hold such an operand instead -
// in a function that is optimized, not variadic, touches no volatile storage, has no asm statement and does not
// call setjmp (there everything stays as it was), and whose calls pass six arguments at most, since the seventh
// and after travel in these registers.
void Tms6747::planHeld(const Function &fn) {
    heldFree_.clear();
    returnReg_.clear();
    if (optimize_ <= 0 || fn.touchesVolatile() || fn.isVariadic() || fn.hasAsm() || fn.interrupt() != 0) return;
    LocalScan scan(target_);
    scan.scan(fn);
    if (scan.returnsTwice || !scan.hasCall || fn.params().size() > 6 || scan.maxArgs > 6) return;
    static const char *const kSaved[] = { "B13", "B12", "B11", "B10", "A13", "A12", "A11", "A10" };
    for (const char *r : kSaved) if (!varRegs_.count(r)) heldFree_.push_back(r);
    // The first of them - on B3's side where one is free there - for the return address.
    if (!heldFree_.empty()) { returnReg_ = heldFree_.front(); heldFree_.erase(heldFree_.begin()); }
}
// The frame as the second word of TI's exception index entry (tdeh_pr_c6000):
// personality 3, SP restored from A15 (0x7f), the pop bitmask in the order
// A15, B15-B10, B3, A14-A10 from bit 12 down, and B3 the return register.
unsigned Tms6747::unwindWord(bool needFrame) const {
    static const struct { const char *reg; int bit; } bits[] = {
        { "A15", 12 }, { "B13", 9 }, { "B12", 8 }, { "B11", 7 }, { "B10", 6 }, { "B3", 5 },
        { "A13", 3 }, { "A12", 2 }, { "A11", 1 }, { "A10", 0 } };
    unsigned mask = 0;
    if (needFrame)
        for (const std::string &r : savedRegs())
            for (size_t k = 0; k < sizeof bits / sizeof bits[0]; k++)
                if (r == bits[k].reg) mask |= 1u << bits[k].bit;
    return 0x83000000u | (needFrame ? 0x7fu << 17 : 0u) | (mask << 4) | 7u;
}

// -g: a type's name for the debugger, an array's bounds in C's order - int [2][3], where describe() reads
// the nesting inside out (int [3] [2]); every other type as describe() spells it.
static std::string debugName(const Type *t) {
    if (!t->isArray()) return t->describe();
    std::string dims;
    const Type *e = t;
    for (; e->isArray(); e = e->pointee()) dims += "[" + std::to_string(e->length()) + "]";
    return debugName(e) + " " + dims;
}

// -g: the function's parameters and locals in TI's .dwtag spelling, so sim6747 and vm6747 can show them
// (docs\C6747-LOCALS-DESIGN.md). A frame variable is named from A15 - TI's DWARF register 15 - as
// localAddr reaches it; a static one by its symbol. Parameters first, in order, as the CodeView path does.
// A variable of an inner block goes inside that block's DW_TAG_lexical_block, which names the block's
// code by its begin and end label (phase F): the debugger lists it only while the stop is inside.
void Tms6747::emitVariables(const Function &fn) {
    if (lineSource() == nullptr) return;
    out_ << "\t.dwtag\tDW_TAG_subprogram, DW_AT_name(\"" << fn.name() << "\"), DW_AT_low_pc(" << symName(fn.name()) << ")\n";
    emitScope(fn, 0);
    out_ << "\t.dwendtag\n";
}

// a block's own variables (the function's, scope 0, parameters first), then each inner block that declares
// something: as a lexical block when it has code of its own, else folded into this one
void Tms6747::emitScope(const Function &fn, int scope) {
    for (int pass = 0; pass < 2; pass++)
        for (const Local &l : fn.locals()) {
            if (l.scope != scope || l.isParam != (pass == 0) || l.name.empty()) continue;
            // 1.30: a local kept in a register is left out - the .dwtag line names a frame slot, and its slot is not
            // where it is; the debugger then lists no such variable rather than a stale one (as cpp11 does)
            if (l.staticName.empty() && regOf_.count(l.offset) != 0) continue;
            out_ << "\t.dwtag\t" << (l.isParam ? "DW_TAG_formal_parameter" : "DW_TAG_variable")
                 << ", DW_AT_name(\"" << l.name << "\"), DW_AT_type(\"" << debugName(l.type) << "\"), ";
            if (!l.staticName.empty()) out_ << "DW_AT_location[DW_OP_addr " << l.staticName << "]\n";
            else out_ << "DW_AT_location[DW_OP_breg15 " << -(kSaveBytes + l.offset) << "]\n";
            noteType(l.type);
        }
    const std::vector<DwarfBlock> &bs = blocks();
    for (std::size_t b = 1; b < bs.size(); b++) {
        if (bs[b].parent != scope || !declaresAnything(fn, static_cast<int>(b))) continue;
        if (bs[b].begin.empty() || bs[b].end.empty()) { emitScope(fn, static_cast<int>(b)); continue; }
        out_ << "\t.dwtag\tDW_TAG_lexical_block, DW_AT_low_pc(" << bs[b].begin << "), DW_AT_high_pc(" << bs[b].end << ")\n";
        emitScope(fn, static_cast<int>(b));
        out_ << "\t.dwendtag\n";
    }
}

bool Tms6747::declaresAnything(const Function &fn, int scope) const {
    for (const Local &l : fn.locals()) if (l.scope == scope && !l.name.empty()) return true;
    const std::vector<DwarfBlock> &bs = blocks();
    for (std::size_t b = 1; b < bs.size(); b++)
        if (bs[b].parent == scope && declaresAnything(fn, static_cast<int>(b))) return true;
    return false;
}

// -g (1.24, the full-scale audit's D11): every object the file defines at file scope - extern or static - as a
// DW_TAG_variable outside any subprogram, located at its symbol, so the debugger prints and watches it as a
// local; after the functions, so no subprogram is open. A function's static is tagged in its function
// (emitScope) and not again here.
void Tms6747::emitGlobalVariables(const Program &program) {
    if (lineSource() == nullptr) return;
    std::vector<std::string> inFunctions;
    for (const Function &fn : program.functions)
        for (const Local &l : fn.locals()) if (!l.staticName.empty()) inFunctions.push_back(l.staticName);
    std::ostringstream o;
    for (const Global &g : program.globals) {
        if (g.type == nullptr || g.type->isFunction() || g.name.empty() || g.name.find_first_of("$.") != std::string::npos) continue;
        bool local = false;
        for (const std::string &s : inFunctions) if (s == g.name) local = true;
        if (local) continue;
        o << "\t.dwtag\tDW_TAG_variable, DW_AT_name(\"" << g.name << "\"), DW_AT_type(\"" << debugName(g.type)
          << "\"), DW_AT_location[DW_OP_addr " << symName(g.name) << "]\n";
        noteType(g.type);
    }
    file_ += o.str();
}

// A type and every type it is made of, each once: an array's element, a member's type, what a pointer points to.
void Tms6747::noteType(const Type *t) {
    if (t == nullptr || t->isFunction() || t->isVoid()) return;
    for (const Type *seen : debugTypes_) if (seen == t) return;
    debugTypes_.push_back(t);
    if (t->isPointer() || t->isArray()) noteType(t->pointee());
    if (t->isStructOrUnion()) for (const Member &m : t->members()) noteType(m.type);
}

// -g: the types, named as the variables' DW_AT_type names them, each closed by .dwendtag: a base type's size
// and encoding, a pointer's size, an array's element and bound, a struct's or union's members at their
// offsets (a bit-field is left out). The simulators' debugger prints a value from these.
void Tms6747::emitTypes() {
    if (lineSource() == nullptr) return;
    std::ostringstream o;
    for (const Type *t : debugTypes_) {
        const std::string name = debugName(t);
        const int size = t->isComplete() ? t->size(target_) : 0;
        if (t->isPointer()) {
            o << "\t.dwtag\tDW_TAG_pointer_type, DW_AT_name(\"" << name << "\"), DW_AT_type(\"" << (t->pointee()->isFunction() ? std::string("void") : debugName(t->pointee()))
              << "\"), DW_AT_byte_size(" << size << ")\n";
        } else if (t->isArray()) {
            o << "\t.dwtag\tDW_TAG_array_type, DW_AT_name(\"" << name << "\"), DW_AT_type(\"" << debugName(t->pointee())
              << "\"), DW_AT_upper_bound(" << (t->length() - 1) << "), DW_AT_byte_size(" << size << ")\n";
        } else if (t->isStructOrUnion()) {
            o << "\t.dwtag\t" << (t->kind() == Kind::Union ? "DW_TAG_union_type" : "DW_TAG_structure_type") << ", DW_AT_name(\"" << name
              << "\"), DW_AT_byte_size(" << size << ")\n";
            for (const Member &m : t->members())
                if (!m.isBitField() && !m.name.empty())
                    o << "\t.dwtag\tDW_TAG_member, DW_AT_name(\"" << m.name << "\"), DW_AT_type(\"" << debugName(m.type)
                      << "\"), DW_AT_data_member_location(" << m.offset << ")\n";
        } else {
            const char *enc = t->isFloating() ? "DW_ATE_float"
                            : t->kind() == Kind::Char || t->kind() == Kind::SChar ? "DW_ATE_signed_char"
                            : t->kind() == Kind::UChar ? "DW_ATE_unsigned_char"
                            : (t->kind() == Kind::UShort || t->kind() == Kind::UInt || t->kind() == Kind::ULong || t->kind() == Kind::ULongLong) ? "DW_ATE_unsigned"
                            : "DW_ATE_signed";
            o << "\t.dwtag\tDW_TAG_base_type, DW_AT_name(\"" << name << "\"), DW_AT_byte_size(" << size << "), DW_AT_encoding(" << enc << ")\n";
        }
        o << "\t.dwendtag\n";
    }
    file_ += o.str();
}

// **An interrupt service routine's entry** (1.10; TI's `interrupt`, with CCS 7.4 for reference). The vector table
// branches to the function's name with the interrupted code's registers live in all of them, so what is at that
// name is this: every register a C function may change is saved - A0-A9, A16-A31, B0-B9, B16-B31 (the C6000 EABI's
// save-on-call set, B3 among them) and the loop buffer's ILC and RILC - the function's body, compiled as any
// function is under the name <name>$body, is called, everything is put back, and the return is through IRP, which
// gives GIE back - NRP for the NMI's. cl6x saves only what a routine that calls nothing uses; this saves all, as
// cl6x does for a routine that calls another, and is the same for both.
// The frame is taken before anything is stored: this compiler's code keeps a live word at *SP, where TI's
// convention has a free one, and the entry must be safe over both.
static std::string interruptEntry(const std::string &name, const std::string &body, bool isStatic, bool nmi) {
    std::vector<std::string> regs;
    for (int k = 0; k < 10; k++) regs.push_back("A" + std::to_string(k));
    for (int k = 16; k < 32; k++) regs.push_back("A" + std::to_string(k));
    for (int k = 0; k < 10; k++) regs.push_back("B" + std::to_string(k));
    for (int k = 16; k < 32; k++) regs.push_back("B" + std::to_string(k));
    const int ilc = 4 * static_cast<int>(regs.size()) + 4, frame = (ilc + 8 + 7) / 8 * 8;
    std::string s;
    if (!isStatic) s += "\t.global " + name + "\n";
    s += name + ":\n\tADDK\t-" + std::to_string(frame) + ", B15\n";
    for (size_t k = 0; k < regs.size(); k++) s += "\tSTW\t" + regs[k] + ", *+B15(" + std::to_string(4 * (k + 1)) + ")\n";
    s += "\tMVC\tILC, B0\n\tMVC\tRILC, B1\n";
    s += "\tSTW\tB0, *+B15(" + std::to_string(ilc) + ")\n\tSTW\tB1, *+B15(" + std::to_string(ilc + 4) + ")\n";
    s += "\tCALLP\t" + body + ", B3\n";
    s += "\tLDW\t*+B15(" + std::to_string(ilc) + "), B0\n\tLDW\t*+B15(" + std::to_string(ilc + 4) + "), B1\n\tNOP\t4\n";
    s += "\tMVC\tB0, ILC\n\tMVC\tB1, RILC\n";
    for (size_t k = 0; k < regs.size(); k++) s += "\tLDW\t*+B15(" + std::to_string(4 * (k + 1)) + "), " + regs[k] + "\n";
    s += "\tADDK\t" + std::to_string(frame) + ", B15\n";
    s += std::string("\tB\t") + (nmi ? "NRP" : "IRP") + "\n\tNOP\t5\n";
    return s;
}

void Tms6747::emitFunction(const Function &fn) {
    resetLabels();
    functionName_ = fn.name();
    labelPrefix_ = "L." + fn.name() + ".";
    returnLabel_ = "L.return." + fn.name();
    hasCall_ = false;
    stackBytes_ = 0;
    usesSavedArgRegs_ = false;
    usesSavedPairRegs_ = false;
    heldUsed_.clear();
    // 1.31: not where the stack pointer moves under the body (alloca), nor in an interrupt routine, nor at -O0 - and
    // not in a function that touches volatile storage, is variadic, has an asm statement or calls setjmp: those keep
    // the frame and the calls 1.30 gave them.
    fixedCallArea_ = optimize_ > 0 && !fn.callsAlloca() && fn.interrupt() == 0 && !fn.touchesVolatile() && !fn.isVariadic() && !fn.hasAsm();
    if (fixedCallArea_) { LocalScan twice(target_); twice.scan(fn); if (twice.returnsTwice) fixedCallArea_ = false; }

    sretSlot_ = fn.sretSlot();

    // Which parameters the caller put on the stack, and where a variadic
    // function's unnamed arguments start.
    std::size_t regCount = static_cast<std::size_t>(abi_.intCount);
    firstStack_ = regCount;
    vaStart_ = 0;
    if (fn.isVariadic()) {
        std::size_t named = fn.params().size();
        std::size_t last = named > 0 ? named - 1 : 0;
        if (last < firstStack_) firstStack_ = last;
        vaStart_ = (stackParamOffset(fn.params(), named) + 3) / 4 * 4;   // a word past a packed char
    }

    // 1.30: the locals that live in registers. A function with no call in its source may use the registers a call
    // would destroy; if its code turns out to call a helper all the same - a division, a conversion - the body is
    // written again without them.
    // 1.10.49, under --ir: the body from the optimizer group's IR where the unit holds the function and the lowering
    // takes it (Tms6747Lower.cpp) - its values in the registers the allocation gave them, its arguments moved there by
    // its own first lines. Everything after is as for the walker's text.
    const bool lowered = lowerFunction(fn, kSaveBytes);
    if (!lowered) {
    planRegisters(fn, true);
    planHeld(fn);
    // -g: each block's begin and end label, so its variables can be tagged with the code they live in
    if (lineSource() != nullptr) resetBlocks(fn.blocks());
    // The body goes first, into its own text, because what it does decides the prologue: B3 saved for a call, A10/B10/A12/B12 for one past six arguments.
    fn.body().accept(*this);
    }
    if (!lowered && leafRegs_ && hasCall_) {
        out_.str(std::string());
        resetLabels();
        hasCall_ = false;
        stackBytes_ = 0;
        usesSavedArgRegs_ = false;
        usesSavedPairRegs_ = false;
        heldUsed_.clear();
        planRegisters(fn, false);
        planHeld(fn);
        if (lineSource() != nullptr) resetBlocks(fn.blocks());
        fn.body().accept(*this);
    }
    // -g (1.24, D10): the closing brace has a line of its own, as cl6x writes it, so the code after the last
    // statement - an `if` that was not taken, the epilogue - is not the last statement's line
    if (lineSource() != nullptr)
        if (const Block *b = dynamic_cast<const Block *>(&fn.body())) markLine(b->endPos());
    // Falling off the end returns 0 - main's C99 meaning, and what the other
    // backends do for every function - or the result pointer for a struct.
    if (lowered) { }                                      // every way out of a lowered body is a return of its own
    else if (sretSlot_ != 0) { localAddr(sretSlot_, "A4"); out_ << "\tLDW\t*A4, A4\n\tNOP\t4\n"; }
    else if (isWide(fn.returns())) out_ << "\tZERO\tA5:A4\n";
    else out_ << "\tZERO\tA4\n";
    std::string body = out_.str();
    out_.str(std::string());
    if (sretSlot_ != 0) {
        // The caller's pointer to where the result goes, from A3, kept in
        // its slot for the return to find - before the parameters are copied
        // in, since a struct parameter's copy goes through A3.
        localAddr(sretSlot_, "A0");
        out_ << "\tSTW\tA3, *A0\n";
    }
    if (!lowered) emitParams(fn);
    std::string params = out_.str();
    out_.str(std::string());

    // 1.29: a function #pragma CODE_SECTION names goes into its section, as TI's cl6x puts it, and its unwind entry
    // into .c6xabi.exidx:<section> - asm6x ties that table to the code section its name ends with
    std::string section = ".text";
    if (codeSections_) {
        const std::map<std::string, std::string>::const_iterator cs = codeSections_->find(fn.name());
        if (cs != codeSections_->end()) section = cs->second;
    }
    if (section == ".text") out_ << "\t.text\n";
    else out_ << "\t.sect\t\"" << section << "\"\n";
    // an interrupt service routine: its entry at the name, the function itself under <name>$body
    const std::string entry = fn.interrupt() != 0 ? fn.name() + "$body" : symName(fn.name());
    if (fn.interrupt() != 0) out_ << interruptEntry(symName(fn.name()), entry, fn.isStatic(), fn.interrupt() == 2);
    else if (!fn.isStatic()) out_ << "\t.global " << symName(fn.name()) << "\n";
    out_ << entry << ":\n";
    markLine(fn.pos());                                   // -g: the function's own line, as cl6x's first .dwpsn names it
    emitVariables(fn);

    // **-O1 and above: the function's code, prologue to return, through cpp11's C6000 scheduler** - the NOPs that pad
    // every latency taken out and the instructions packed in parallel to the hazards that remain - which takes the
    // serial text this backend writes as it takes cpp11's (docs\Runtime_Design.md section 16, the scoping). Not a
    // function that may touch volatile storage: the scheduler reorders memory accesses and asks no qualifier. Nor one
    // with an asm statement (1.12), whose line the scheduler does not read.
    const bool schedule = optimize_ > 0 && !fn.touchesVolatile() && !fn.hasAsm();
    std::string head = out_.str();
    out_.str(std::string());

    int frame = align8(fn.frameSize()) + (lowered ? lowerExtra_ : 0);
    bool needFrame = frame > 0 || hasCall_ || !fn.params().empty() || sretSlot_ != 0 || fn.callsAlloca();
    if (hasCall_ && !returnReg_.empty()) heldUsed_.insert(returnReg_);      // 1.31: saved with the frame, like an operand's
    std::vector<std::string> saved = savedRegs();
    // **1.31, -O1 and above: no frame where the code names none.** A function that calls nothing, saves nothing and
    // whose parameters and locals all went into registers set up A15 and 56 bytes of stack and dropped them again -
    // nine cycles of `least(a, b)`. Its text is looked at: no A15 (a local or a parameter in memory, an address), no
    // B3, and no debugger's description, which places variables by A15. What it pushes goes below the caller's B15
    // as it went below its own. Scheduled functions only: one with volatile storage or an asm statement keeps its frame.
    if (needFrame && optimize_ > 0 && schedule && !hasCall_ && sretSlot_ == 0 && !fn.callsAlloca() && fn.interrupt() == 0 &&
        !fn.isVariadic() && saved.size() == 1 && lineSource() == nullptr) {
        const std::string text = params + body;
        if (text.find("A15") == std::string::npos && text.find("B3") == std::string::npos) needFrame = false;
    }
    if (needFrame) {
        out_ << "\tSTW\tA15, *B15\n";               // in the caller's word
        out_ << "\tMV\tB15, A15\n";
        // 1.10: the frame is taken before anything is stored in it. The saves came first, below a stack pointer not
        // yet moved, and an interrupt between a save and the move wrote its own frame over B3 (the stress of the
        // timer example: a return to 0x68).
        spAdjust(-(kSaveBytes + frame + (fixedCallArea_ && hasCall_ ? 8 : 0)));      // 1.31: and the callee's word
        for (size_t k = 1; k < saved.size(); k++)     // a leaf leaves B3 alone
            out_ << "\tSTW\t" << saved[k] << ", *-A15(" << 4 * k << ")\n";
        if (hasCall_ && !returnReg_.empty()) out_ << "\tMV\tB3, " << returnReg_ << "\n";     // 1.31
    }

    out_ << params << body;

    out_ << returnLabel_ << ":\n";
    if (needFrame) {
        const bool kept = hasCall_ && !returnReg_.empty();      // 1.31: the return address from its register
        if (kept) out_ << "\tMV\t" << returnReg_ << ", B3\n";
        for (size_t k = 1; k < saved.size(); k++)
            if (!(kept && saved[k] == "B3")) out_ << "\tLDW\t*-A15(" << 4 * k << "), " << saved[k] << "\n";
        out_ << "\tMV\tA15, B15\n";                 // drop the frame: SP = FP
        out_ << "\tLDW\t*A15, A15\n\tNOP\t4\n";      // the caller's FP, last
    }
    out_ << "\tB\tB3\n\tNOP\t5\n";
    const std::string code = out_.str();
    out_.str(std::string());
    // 1.34: the scheduled text's empty branch slots take the packets at the branch's target (fillBranchSlots, above) - not
    // under -g, where a line's instructions stay where its .dwpsn says they are.
    std::string text = code;
    if (schedule) text = lineSource() == nullptr ? fillBranchSlots(c6xSchedule(code, optimize_)) : c6xSchedule(code, optimize_);
    else if (optimize_ > 0 && fn.touchesVolatile() && !fn.hasAsm() && lineSource() == nullptr && std::getenv("C90_C6XVOLATILE") == nullptr) {
        // **1.34: a function that may touch volatile storage is scheduled too, with every access of its memory marked
        // volatile** - c90's types do not keep the qualifier, so all of them are (those through B15 apart: the
        // expression stack and the outgoing arguments, no object of the program's). The scheduler then keeps each
        // marked access, once, and in its order among the others, and says so if a pass lost one - the function is
        // then written as it was. Its locals stay in memory, as before. The first level only: no loop is unrolled or
        // pipelined. Until now such a function was the -O0 text whole: `volatile` anywhere in a body - a device
        // register, a flag an interrupt sets - cost every statement of it its padding.
        bool lost = false;
        const std::string scheduled = c6xSchedule(c6xMarkVolatile(code, 0), 1, &lost);
        if (!lost) text = fillBranchSlots(scheduled);
    }
    out_ << head << text;
    // TI's index entry for every function: any return address on the stack.
    char word[16];
    std::snprintf(word, sizeof word, "0x%08x", unwindWord(needFrame));
    exidxSections_.insert(section);
    out_ << "\t.sect\t\".c6xabi.exidx:" << section << "\"\n\t.align\t4\n"
         << "\t.ulong\t$EXIDX_FUNC(" << entry << ")\n\t.ulong\t" << word << "\n\t.text\n";

    file_ += out_.str();
    out_.str(std::string());
}

void Tms6747::run(const Program &program) {
    codeSections_ = &program.codeSections;
    // TI's asm statements at file scope (1.12), in the file's order, before the data and the code
    for (const std::string &line : program.fileAsm) file_ += line + "\n";
    emitData(program);
    file_ += out_.str();
    out_.str(std::string());
    for (const Function &fn : program.functions) defined_.insert(fn.name());
    for (const Function &fn : program.functions) emitFunction(fn);
    // TI's __cregister (1.11): the control registers the file reads and writes, a routine of one MVC for each. A
    // read lands in B4 - MVC out of a control register is the B side's - and is in A4 when the branch is taken; a
    // write is done in the branch's delay slots, and A4, the value written, is the routine's value too.
    for (const std::string &r : program.cregisterGets)
        file_ += "\t.text\n__cregister_get_" + r + ":\n\tMVC\t" + r + ", B4\n\tB\tB3\n\tMV\tB4, A4\n\tNOP\t4\n";
    for (const std::string &r : program.cregisterSets)
        file_ += "\t.text\n__cregister_set_" + r + ":\n\tMV\tA4, B4\n\tB\tB3\n\tMVC\tB4, " + r + "\n\tNOP\t4\n";
    if (usesSqrt_) file_ += sqrtRoutine();
    emitGlobalVariables(program);
    emitTypes();
    // The personality routine the index entries name by number, which the
    // linker cannot otherwise see them need.
    // 1.29: from each index table the file has - .c6xabi.exidx:.text, and one for each section #pragma CODE_SECTION opened:
    // a file whose functions all went elsewhere has no .c6xabi.exidx:.text, and asm6x refused the line naming it
    if (!exidxSections_.empty()) file_ += "\t.global\t__c6xabi_unwind_cpp_pr3\n";
    for (const std::string &s : exidxSections_)
        file_ += "\t.symdepend\t\"__c6xabi_unwind_cpp_pr3\", \".c6xabi.exidx:" + s + "\"\n";
    sink_ << tiExternals(tiSpelling(file_));
}
