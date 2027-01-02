// IrGenStmt.cpp - 2026-12-23 - G. R. Akhtar
// Statements into instructions and blocks: declarations, the three kinds of
// assignment, printing, the branches and the loops.
// ISO C++14.
#include "IrGen.h"
#include "Library.h"

#include <algorithm>

namespace shalimar {

namespace {

enum { ShmInt = 0, ShmReal = 1, ShmChar = 2 };

int scalarCode(const Type* type) {
    const Type* scalar = type->scalar();
    return scalar == Type::realType() ? ShmReal : scalar == Type::charType() ? ShmChar : ShmInt;
}

std::string setter(const Type* element) {
    return element->isArray() ? "shm_set_ref" : element == Type::realType() ? "shm_set_real"
         : element == Type::charType() ? "shm_set_char" : "shm_set_int";
}

// Whether working out an expression may change a text: a function of the program may, and one that answers in a text.
bool mayChange(const Expr* node) {
    if (!node) return false;
    if (node->kind == Expr::Call && (node->builtin < 0 || answersInText(builtin(node->builtin)))) return true;
    for (const Expr* each : node->items)
        if (mayChange(each)) return true;
    return mayChange(node->left) || mayChange(node->right);
}

const std::vector<Expr*>::size_type kMostJoined = 30;   // each has a bit of an int, and one more text may stand first

// The parts of a + b + 'c', to be joined straight into the text that takes them. a + b is read before what
// comes after b is worked out, so nothing that comes after may change them.
bool isJoined(Expr& node, std::vector<Expr*>& parts) {
    if (node.type != Type::text()) return false;
    if (node.kind == Expr::Convert) parts.push_back(&node);
    if (node.kind != Expr::Binary) return node.kind == Expr::Convert;
    Expr* first = &node;
    for (; first->kind == Expr::Binary; first = first->left) parts.push_back(first->right);
    parts.push_back(first);
    std::reverse(parts.begin(), parts.end());
    for (std::vector<Expr*>::size_type i = 2; i < parts.size(); ++i)
        if (mayChange(parts[i])) return false;
    return parts.size() <= kMostJoined;
}

}

void IrGen::statement(Stmt& node) {
    if (node.kind == Stmt::Call && node.value->isOmitted) return;
    at(node.line, "shm_line");
    const std::vector<int>::size_type lent = lent_.size();
    switch (node.kind) {
    case Stmt::Declare:        declare(node);        break;
    case Stmt::Assign:         assign(node);         break;
    case Stmt::CompoundAssign: compoundAssign(node); break;
    case Stmt::MultiAssign:    multiAssign(node);    break;
    case Stmt::Call:           value(*node.value);   break;
    case Stmt::Return:         returns(node);        break;
    case Stmt::Print:          print(node);          break;
    case Stmt::If:             branches(node);       break;
    case Stmt::While:          whileLoop(node);      break;
    case Stmt::For:
        if (node.start->type == Type::realType()) realLoop(node);
        else intLoop(node);
        break;
    case Stmt::Break:          jump(loops_.back().breakTo);    break;
    case Stmt::Continue:       jump(loops_.back().continueTo); break;
    }
    giveBackRoom(lent);
}

// The line a run-time error is to name. A statement says it as it starts; it is said again, by
// shm_line_back, wherever something of another line has run since: after a call, and before a condition
// that is tested a second time or stands on a line of its own.
void IrGen::at(int line, const char* teller) {
    if (source_ && source_->isPrelude) return;
    line_ = line;
    const SourceLine& origin = lines_->at(line);
    const int unit = constant(origin.file);
    call(teller, IrNone, unit, constant(origin.number));
}

void IrGen::block(Block& body) {
    for (Stmt* each : body) statement(*each);
}

void IrGen::declare(Stmt& node) {
    const Symbol& symbol = *node.symbol;
    if (symbol.isGlobal) describe(symbol, symbol.slot);
    if (node.type->isMatrix()) {
        matrixDeclare(node);
        return;
    }
    if (!node.type->isArray()) {
        const int initial = node.value ? value(*node.value)
                          : node.type == Type::realType() ? real(0.0) : constant(0);
        write(symbol, initial);
        if (symbol.isGlobal) call("shm_globals_made", IrNone, constant(symbol.slot + 1));
        return;
    }

    const int rank = static_cast<int>(node.items.size());
    const int extents = slot(IrI64, rank);
    for (int i = 0; i < rank; ++i) storeLocal(IrI64, extents + i, widen(value(*node.items[i])));
    renew(symbol);
    write(symbol, makeArray(scalarCode(node.type), rank, extents));
    if (symbol.isGlobal) call("shm_globals_made", IrNone, constant(symbol.slot + 1));

    if (!node.value || node.value->isOmitted) return;
    std::vector<Expr*> parts;
    if (isJoined(*node.value, parts)) {
        const std::vector<int> made = makeParts(parts);
        join(read(symbol), -1, parts, made);
        return;
    }
    const int initial = reading(*node.value);
    if (!node.value->type) return;
    fitting(*node.value, initial, read(symbol));
    call("shm_array_fill", IrNone, read(symbol), initial);
    spent(*node.value, initial);
}

// A variable is to have a new array, which the function gives back when it returns unless something else may
// hold it by then. One made here before, on an earlier turn or in a block beside this one, is given back now.
void IrGen::renew(const Symbol& symbol) {
    if (symbol.isGlobal || !source_ || keeping_.isKept(*source_, symbol)) return;
    const int place = slotOf(symbol);
    const bool isFirst = owned_.insert(place).second;
    if (!isFirst || !loops_.empty()) call("shm_array_release", IrNone, loadLocal(IrPtr, place));
}

// A scalar is stored. An element is set. An array is filled from the value,
// except that a name made here takes a fresh array as it is, and any other
// array by being made to its length first.
void IrGen::assign(Stmt& node) {
    if (node.target->type->isMatrix() || node.target->matrixOp != MatrixOp::None) {
        matrixAssign(node);
        return;
    }
    if (node.target->kind == Expr::Index) {
        Expr& target = *node.target;
        const int base = value(*target.left);
        const int index = value(*target.right);
        if (!keepsRoom(target.type, source_)) {
            replace(target.type, base, index, *node.value);
            return;
        }
        std::vector<Expr*> parts;
        if (isJoined(*node.value, parts)) {
            const std::vector<int> made = makeParts(parts);
            join(element(target.type, base, index), -1, parts, made);
            return;
        }
        const int assigned = reading(*node.value);
        call("shm_array_fill", IrNone, element(target.type, base, index), assigned);
        spent(*node.value, assigned);
        return;
    }

    const Symbol& symbol = *node.symbol;
    const Expr::Kind made = node.value->kind;
    if (!symbol.type->isArray() ||
        (node.creates && (made == Expr::ArrayLit || made == Expr::StrLit || made == Expr::Binary))) {
        const int given = value(*node.value);
        if (symbol.type->isArray()) renew(symbol);
        write(symbol, given);
        return;
    }
    std::vector<Expr*> parts;
    if (!node.creates && isJoined(*node.value, parts)) {
        const std::vector<int> joined = makeParts(parts);
        join(read(symbol), -1, parts, joined);
        return;
    }
    const int assigned = reading(*node.value);
    if (node.creates) {
        const int length = slot(IrI64);
        storeLocal(IrI64, length, widen(call("shm_array_dim", IrI32, assigned, constant(0))));
        renew(symbol);
        write(symbol, makeArray(scalarCode(symbol.type), 1, length));
    }
    if (made == Expr::ArrayLit) fitting(*node.value, assigned, read(symbol));
    call("shm_array_fill", IrNone, read(symbol), assigned);
    spent(*node.value, assigned);
}

// An element, or a row of numbers. A list for a row of rows is made over in that row's shape, which a row
// left out of the list does not give.
void IrGen::replace(const Type* type, int base, int index, Expr& given) {
    int assigned = value(given);
    if (type->isArray()) {
        const bool isTable = given.kind == Expr::ArrayLit && type->rank() > 1;
        const int before = isTable || given.isUnproven || !given.lengths.empty() ? element(type, base, index) : -1;
        fitting(given, assigned, before);
        if (isTable) {
            const int list = assigned;
            assigned = call("shm_array_like", IrPtr, before, list);
            spent(given, list);
        }
    }
    call(setter(type), IrNone, base, index, assigned);
}

// Where only the running program knows the sizes, it compares what is given with what is there.
void IrGen::fitting(const Expr& node, int given, int array) {
    if (node.isUnproven) {
        call("shm_array_match", IrNone, array, given);
        return;
    }
    for (std::vector<std::int64_t>::size_type axis = 0; axis < node.lengths.size(); ++axis) {
        if (!node.lengths[axis]) continue;
        const int which = constant(static_cast<std::int64_t>(axis));
        call("shm_array_expect", IrNone, array, which, constant(node.lengths[axis]));
    }
}

// An element's array and index are worked out once, for the reading and the writing.
void IrGen::compoundAssign(Stmt& node) {
    Expr& target = *node.target;
    const Type* type = target.type;
    if (type->isMatrix() || target.matrixOp != MatrixOp::None) {
        matrixCompound(node);
        return;
    }
    const bool isElement = target.kind == Expr::Index;
    const int base = isElement ? value(*target.left) : -1;
    const int index = isElement ? value(*target.right) : -1;
    const int before = isElement ? element(type, base, index) : value(target);
    if (type->isArray() && !(isElement && !keepsRoom(type, source_))) {
        std::vector<Expr*> parts;
        if (!isJoined(*node.value, parts)) parts.assign(1, node.value);
        const std::vector<int> made = makeParts(parts);
        join(before, before, parts, made);
        return;
    }
    const int change = type->isArray() ? reading(*node.value) : value(*node.value);

    int after;
    if (type->isArray()) {
        after = call("shm_text_concat", IrPtr, before, change);
    } else {
        // As n : n + x would: in real if either is, and narrowed only once the sum is made.
        const Type* given = node.value->type;
        const Type* wide = given == Type::realType() ? given : type;
        const std::string op = std::string(wide == Type::realType() ? "shm_real_" : "shm_int_") + (node.isAdd ? "add" : "sub");
        const int from = convert(before, type, wide);
        const int by = convert(change, given, wide);
        after = convert(call(op, kindOf(wide), from, by), wide, type);
    }

    if (!type->isArray()) {
        if (isElement) setElement(type, base, index, after);
        else write(*target.symbol, after);
        return;
    }
    spent(*node.value, change);
    setElement(type, base, index, after);
}

void IrGen::multiAssign(Stmt& node) {
    Expr& callee = *node.value;
    int outputs = -1;
    const int result = callee.builtin >= 0 ? libraryCall(callee) : userCall(callee, outputs);

    if (outputs < 0) {
        const Type* given = callee.builtin >= 0 ? callee.type : callee.callee->outputs[0];
        write(*node.symbols[0], convert(result, given, node.symbols[0]->type));
        return;
    }
    int place = outputs;
    for (std::vector<const Symbol*>::size_type i = 0; i < node.symbols.size(); ++i) {
        const Type* given = callee.callee->outputs[i];
        if (given->isMatrix()) {
            matrixCopy(matrixAddress(*node.symbols[i], true), addressOf(place), given);
        } else {
            const int output = loadLocal(kindOf(given), place);
            write(*node.symbols[i], convert(output, given, node.symbols[i]->type));
        }
        place += slotsOf(given);
    }
}

void IrGen::print(Stmt& node) {
    for (Expr* each : node.items) {
        Expr& item = *each;
        if (item.type && item.type->isMatrix()) {
            matrixPrint(item);
            continue;
        }
        const int printed = reading(item);
        if (item.kind == Expr::Precision) continue;

        const Type* type = item.type;
        const char* printer = type->isArray() ? "shm_print_array" : type == Type::charType() ? "shm_print_char"
                            : type == Type::realType() ? "shm_print_real" : "shm_print_int";
        call(printer, IrNone, printed);
        spent(item, printed);
    }
    if (node.newline) call("shm_line_end", IrNone);
}

void IrGen::returns(Stmt& node) {
    const Prototype& proto = source_->proto;
    if (handsBack(proto)) {
        for (std::vector<Expr*>::size_type i = 0; i < node.items.size(); ++i) {
            const int result = value(*node.items[i]);
            const int address = loadLocal(IrPtr, outBase_ + static_cast<int>(i));
            if (proto.outputs[i]->isMatrix()) {
                matrixCopy(address, result, proto.outputs[i]);
                continue;
            }
            IrInst& store = emit(IrInst::StoreMem, kindOf(proto.outputs[i]));
            store.args.push_back(address);
            store.args.push_back(result);
        }
    } else if (!node.items.empty()) {
        storeLocal(fn_->result, resultSlot_, value(*node.items[0]));
    }
    jump(exit_);
}

void IrGen::branches(Stmt& node) {
    const int done = newBlock();
    for (Branch& arm : node.branches) {
        const int then = newBlock();
        const int next = newBlock();
        if (&arm != &node.branches.front()) at(arm.line, "shm_line_back");
        branch(condition(*arm.condition), then, next);
        enter(then);
        block(arm.body);
        emit(IrInst::Br, IrNone).target = done;
        if (line_ > 0) line_ = arm.line;
        enter(next);
    }
    if (node.hasElse) block(node.body);
    emit(IrInst::Br, IrNone).target = done;
    if (line_ > 0) line_ = node.line;
    enter(done);
}

void IrGen::loopBody(Stmt& node, int continueTo, int done) {
    loops_.emplace_back(done, continueTo);
    block(node.body);
    loops_.pop_back();
    emit(IrInst::Br, IrNone).target = continueTo;
    if (line_ > 0) line_ = node.line;
}

void IrGen::whileLoop(Stmt& node) {
    const int top = newBlock();
    const int body = newBlock();
    const int done = newBlock();
    emit(IrInst::Br, IrNone).target = top;

    enter(top);
    at(node.line, "shm_line_back");
    branch(condition(*node.value), body, done);
    enter(body);
    loopBody(node, top, done);
    enter(done);
}

// The runtime keeps the count in 64 bits, so a counter that reaches the end
// of int stops instead of wrapping.
void IrGen::intLoop(Stmt& node) {
    const int end = slot(IrI32);
    const int step = slot(IrI32);
    const int pass = slot(IrI64);
    const int counter = slotOf(*node.symbol);

    storeLocal(IrI32, end, value(*node.end));
    storeLocal(IrI32, step, node.step ? value(*node.step) : constant(1));
    call("shm_loop_int_check", IrNone, loadLocal(IrI32, step));
    storeLocal(IrI64, pass, widen(value(*node.start)));

    const int top = newBlock();
    const int body = newBlock();
    const int advance = newBlock();
    const int done = newBlock();
    emit(IrInst::Br, IrNone).target = top;

    enter(top);
    const int count = loadLocal(IrI64, pass);
    const int last = loadLocal(IrI32, end);
    branch(call("shm_loop_int_run", IrI32, count, last, loadLocal(IrI32, step)), body, done);

    enter(body);
    storeLocal(IrI32, counter, narrow(loadLocal(IrI64, pass)));
    loopBody(node, advance, done);

    enter(advance);
    const int reached = loadLocal(IrI64, pass);
    storeLocal(IrI64, pass, call("shm_loop_int_advance", IrI64, reached, loadLocal(IrI32, step)));
    emit(IrInst::Br, IrNone).target = top;
    enter(done);
}

// The counter of a real loop is start + pass * step, computed afresh each
// time round, so the steps do not accumulate their rounding.
void IrGen::realLoop(Stmt& node) {
    const int start = slot(IrF64);
    const int end = slot(IrF64);
    const int step = slot(IrF64);
    const int pass = slot(IrF64);
    const int counter = slotOf(*node.symbol);

    storeLocal(IrF64, start, value(*node.start));
    storeLocal(IrF64, end, value(*node.end));
    storeLocal(IrF64, step, node.step ? value(*node.step) : real(1.0));
    const int first = loadLocal(IrF64, start);
    const int last = loadLocal(IrF64, end);
    call("shm_loop_real_check", IrNone, first, last, loadLocal(IrF64, step));
    storeLocal(IrF64, pass, real(0.0));

    const int top = newBlock();
    const int body = newBlock();
    const int advance = newBlock();
    const int done = newBlock();
    emit(IrInst::Br, IrNone).target = top;

    enter(top);
    const int from = loadLocal(IrF64, start);
    const int by = loadLocal(IrF64, step);
    storeLocal(IrF64, counter, call("shm_loop_real_value", IrF64, from, by, loadLocal(IrF64, pass)));
    const int now = loadLocal(IrF64, counter);
    const int until = loadLocal(IrF64, end);
    branch(call("shm_loop_real_run", IrI32, now, until, loadLocal(IrF64, step)), body, done);

    enter(body);
    loopBody(node, advance, done);

    enter(advance);
    const int passes = loadLocal(IrF64, pass);
    storeLocal(IrF64, pass, call("shm_real_add", IrF64, passes, real(1.0)));
    emit(IrInst::Br, IrNone).target = top;
    enter(done);
}

}
