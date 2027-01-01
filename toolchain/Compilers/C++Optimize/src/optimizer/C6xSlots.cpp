#include "C6xSched.h"
#include "C6xModel.h"

#include <algorithm>
#include <cctype>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <map>
#include <memory>
#include <set>
#include <sstream>
#include <string>
#include <vector>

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
    const char *mode_ = std::getenv("CPP11_C6XSLOTS");      // 0: nothing (asked before this); 1: from the target only; 2: no loads moved; 3: no extension; 4: no scans
    std::set<std::pair<std::size_t, int> > seen_;
    std::string pred_;
    int slack_ = 0, work_ = 0;
    bool ok_ = true;
    bool exact_ = false;        // back(): the NOPs that end a branch's slots are counted too - nothing more will be put there
};

}   // namespace

// The scheduled text of one function with its branches' empty slots filled; the text itself where none could be.
std::string c6xFillSlots(const std::string &text) {
    const char *off = std::getenv("CPP11_C6XSLOTS");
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
    if (std::getenv("CPP11_C6XEXIT")) return t.now;
    { C6xTimed lap("slots: exitTests"); t.take(t.filler().exitTests()); }
    return t.now;
}
