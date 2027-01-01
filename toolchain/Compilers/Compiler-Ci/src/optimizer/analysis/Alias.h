#pragma once

// **Alias analysis by base and offset** (the design's analysis\Alias.cpp): whether two memory accesses may touch the
// same bytes. Each address is followed back through ptradds with constant offsets to its root - a global, a frame
// slot, or some other pointer (an argument, a loaded pointer, a phi) - and an offset from it when every step was
// constant. Two distinct objects (two globals, two slots, a global and a slot) never meet; one object meets itself
// only where the byte ranges overlap; a private slot - one whose address is only ever the address of a load, a store,
// memcpy or memset, never stored, passed or compared - is out of reach of any other pointer and of calls. No
// type-based aliasing (the design's section 6). The scheme is LLVM's BasicAA's first rules, much reduced; the code
// is c90's.
//
// Valid while the function's slot uses do not change (made again after a pass that takes addresses).

#include "../Ir.h"

#include <cstdint>
#include <vector>

namespace ir {

// Where an address points: root + offset (offset known when every step from the root was a constant).
struct MemRef {
    const Value *root = nullptr;
    std::int64_t offset = 0;
    bool knownOffset = true;
    std::int64_t size = -1;          // bytes touched; -1 unknown (a memcpy of a run-time length)
    Type type;                       // a load's or a store's; void for bytes of no one type
};

class AliasInfo {
public:
    explicit AliasInfo(const Function &f);

    // The address of a load or a store with its displacement and the bytes it touches.
    MemRef access(const Inst *loadOrStore) const;
    // An address and a size, followed to its root.
    MemRef locate(const Value *address, std::int64_t displacement, std::int64_t size) const;
    // Whether the slot (a root) is private to the function's own loads and stores.
    bool isPrivate(const Value *root) const;
    // Whether two references may share a byte.
    bool mayAlias(const MemRef &a, const MemRef &b) const;
    // Whether instruction w (a store, a call, memcpy, memset; anything else that writes) may write a byte of r.
    bool mayWrite(const Inst *w, const MemRef &r) const;

private:
    static bool apart(const MemRef &pointed, const MemRef &object);
    int ptrBits_;
    const Module *module_;
    std::vector<char> private_;      // by slot index
};

} // namespace ir
