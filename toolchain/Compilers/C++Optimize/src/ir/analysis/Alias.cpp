#include "Alias.h"

namespace ir {

AliasInfo::AliasInfo(const Function &f) : ptrBits_(f.module() != nullptr ? f.module()->ptrBits() : 64), module_(f.module()) {
    private_.assign(f.slots().size(), 0);
    // a slot is private when its address, through any ptradds of it, is only the address operand of a load, a store,
    // memcpy or memset
    std::vector<const Value *> work;
    for (Slot *s : f.slots()) {
        bool ok = !s->pinned;
        work.assign(1, s);
        for (std::size_t steps = 0; !work.empty() && ok; steps++) {
            if (steps > 4096) { ok = false; break; }
            const Value *v = work.back();
            work.pop_back();
            for (const Use &u : v->uses()) {
                const Inst *i = u.user;
                const Op op = i->op();
                if ((op == Op::Load || op == Op::Store) && u.index == 0) continue;
                if ((op == Op::MemCpy && u.index <= 1) || (op == Op::MemSet && u.index == 0)) continue;
                if (op == Op::PtrAdd && u.index == 0) { work.push_back(i); continue; }
                ok = false;
                break;
            }
        }
        if (s->index() >= 0 && static_cast<std::size_t>(s->index()) < private_.size()) private_[static_cast<std::size_t>(s->index())] = ok;
    }
}

MemRef AliasInfo::locate(const Value *address, std::int64_t displacement, std::int64_t size) const {
    MemRef r;
    r.offset = displacement;
    r.size = size;
    const Value *v = address;
    for (int steps = 0; steps < 64; steps++) {
        if (!v->isInst()) break;
        const Inst *i = static_cast<const Inst *>(v);
        if (i->op() != Op::PtrAdd) break;
        if (i->op(1)->isConstInt()) r.offset += static_cast<const ConstInt *>(i->op(1))->value();
        else r.knownOffset = false;
        v = i->op(0);
    }
    r.root = v;
    return r;
}

MemRef AliasInfo::access(const Inst *i) const {
    MemRef r = locate(i->op(0), i->imm, i->memType.bytes(ptrBits_));
    r.type = i->memType;
    return r;
}

bool AliasInfo::isPrivate(const Value *root) const {
    if (root == nullptr || !root->isSlot()) return false;
    const int k = static_cast<const Slot *>(root)->index();
    return k >= 0 && static_cast<std::size_t>(k) < private_.size() && private_[static_cast<std::size_t>(k)] != 0;
}

bool AliasInfo::apart(const MemRef &pointed, const MemRef &object) {
    const Inst *i = pointed.root->isInst() ? static_cast<const Inst *>(pointed.root) : nullptr;
    if (!pointed.root->isArg() && (i == nullptr || i->op() != Op::Load)) return false;
    return pointed.type.isScalar() && object.type.isScalar() && pointed.size > 1 && object.size > 1 && pointed.type != object.type;
}

bool AliasInfo::mayAlias(const MemRef &a, const MemRef &b) const {
    if (a.root != b.root) {
        const bool ia = a.root->isGlobal() || a.root->isSlot(), ib = b.root->isGlobal() || b.root->isSlot();
        if (ia && ib) return false;                       // two objects
        if (isPrivate(a.root) || isPrivate(b.root)) return false;
        if (module_ != nullptr && (module_->isEnclosed(a.root) || module_->isEnclosed(b.root))) return false;
        // a pointer that may point anywhere - but not one read from memory or handed over that writes an object of the
        // frame as a type it is not read as: the language allows that of characters alone
        if ((a.root->isSlot() && apart(b, a)) || (b.root->isSlot() && apart(a, b))) return false;
        return true;
    }
    if (!a.knownOffset || !b.knownOffset || a.size < 0 || b.size < 0) return true;
    return a.offset < b.offset + b.size && b.offset < a.offset + a.size;
}

bool AliasInfo::mayWrite(const Inst *w, const MemRef &r) const {
    switch (w->op()) {
    case Op::Store:
        return mayAlias(access(w), r);
    case Op::MemCpy: case Op::MemSet: {
        const Value *n = w->op(2);
        const std::int64_t size = n->isConstInt() ? static_cast<const ConstInt *>(n)->value() : -1;
        return mayAlias(locate(w->op(0), 0, size), r);
    }
    case Op::Call:
        return !isPrivate(r.root);
    default:
        return w->writesMemory();
    }
}

} // namespace ir
