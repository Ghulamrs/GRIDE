// **DCE** (the design's pass 10): what no effect needs is erased - marked live from the stores, calls and
// terminators back through their operands, the rest swept. Unlike erasing unused instructions one at a time this
// also takes cycles of phis that only feed each other (a loop's counter no one reads). The mark-and-sweep scheme is
// the textbook one.

#include "Passes.h"

namespace ir {

bool dce(Function &f, PassContext &cx) {
    (void)cx;
    std::vector<char> live(static_cast<std::size_t>(f.maxId()) + 1, 0);
    std::vector<Inst *> work;
    for (Block *b : f.blockList())
        for (Inst *i = b->first(); i != nullptr; i = i->next())
            if (i->hasSideEffects()) {
                live[static_cast<std::size_t>(i->id())] = 1;
                work.push_back(i);
            }
    while (!work.empty()) {
        Inst *i = work.back();
        work.pop_back();
        for (Value *v : i->ops())
            if (Inst *o = asInst(v))
                if (!live[static_cast<std::size_t>(o->id())]) {
                    live[static_cast<std::size_t>(o->id())] = 1;
                    work.push_back(o);
                }
    }
    std::vector<Inst *> dead;
    for (Block *b : f.blockList())
        for (Inst *i = b->first(); i != nullptr; i = i->next())
            if (!live[static_cast<std::size_t>(i->id())]) dead.push_back(i);
    if (dead.empty()) return false;
    for (Inst *i : dead) i->dropOps();
    for (Inst *i : dead) f.erase(i);
    return true;
}

} // namespace ir
