// IrGen.cpp - 2026-12-23 - G. R. Akhtar
// The module and its functions: the file's name for the runtime, the globals'
// initializer, each function's entry and exit; and the instruction builders.
// ISO C++14.
#include "IrGen.h"

#include <algorithm>

namespace shalimar {

IrType typeOf(const Type* type) {
    IrType made;
    if (type->isMatrix()) return IrType(IrType::Real, 0);   // a debugger is shown its first real
    const Type* const scalar = type->scalar();
    made.scalar = scalar == Type::intType() ? IrType::Int : scalar == Type::realType() ? IrType::Real : IrType::Char;
    made.rank = type->rank();
    return made;
}

IrKind kindOf(const Type* type) {
    if (type && (type->isArray() || type->isMatrix())) return IrPtr;
    return type == Type::realType() ? IrF64 : IrI32;
}

std::string symbolOf(const std::string& function) {
    return function == "main" ? "shm_user_main" : "shmf_" + function;
}

IrGen::IrGen(const Target& target) : isHosted_(target.isHosted) {}

void IrGen::run(Program& program, const Source& source, IrModule& module) {
    lines_ = &source;
    module_ = &module;
    module.source = source.files[0];
    module.files = source.files;
    module.globalCount = program.globalCount;

    nameFiles();
    findInitializerReach(program);
    keeping_.find(program, isHosted_);
    initializer(program);
    for (Function* each : program.functions)
        if (isHosted_ || !each->isPrelude) function(*each);
}

// The runtime names the file and the line in what it reports while the program runs.
void IrGen::nameFiles() {
    line_ = 0;
    begin("shm_name_files");
    // First of all, the runtime learns how much the start needs of the stack, and how much there is.
    const int needed = stack(IrInst::Start);
    call("shm_stack_room", IrNone, needed, stack(IrInst::Given));
    for (std::vector<std::string>::size_type i = 0; i < lines_->files.size(); ++i) {
        const int unit = constant(static_cast<std::int64_t>(i));
        call("shm_name_file", IrNone, unit, bytes(Source::leaf(lines_->files[i])));
    }
    emit(IrInst::Ret, IrNone);
}

// A function the globals' initializer can reach may read a global before it
// is made; such a function asks the runtime before every read.
void IrGen::findInitializerReach(const Program& program) {
    std::vector<std::string> wanted;
    collectCalls(program.globals, wanted);
    while (!wanted.empty()) {
        const std::string name = wanted.back();
        wanted.pop_back();
        if (!initializerReaches_.insert(name).second) continue;
        if (const Function* called = program.find(name)) collectCalls(called->body, wanted);
    }
}

void IrGen::begin(const std::string& name) {
    module_->functions.emplace_back();
    fn_ = &module_->functions.back();
    fn_->name = name;
    fn_->blocks.emplace_back();
    block_ = 0;
    slots_.clear();
    named_.clear();
    loops_.clear();
    owned_.clear();
    handed_.clear();
    lent_.clear();
    spare_.clear();
    joined_.clear();
    resultSlot_ = -1;
    outBase_ = -1;
}

void IrGen::initializer(const Program& program) {
    source_ = nullptr;
    checksGlobals_ = true;
    line_ = 0;
    begin("shm_init_globals");
    for (Stmt* global : program.globals) statement(*global);
    emit(IrInst::Ret, IrNone);
}

void IrGen::function(const Function& function) {
    const Prototype& proto = function.proto;
    source_ = &function;
    checksGlobals_ = initializerReaches_.count(proto.name) > 0;
    line_ = function.isPrelude ? 0 : proto.line;
    begin(symbolOf(proto.name));
    if (line_ > 0) {
        fn_->sourceName = proto.name;
        fn_->file = lines_->at(line_).file;
        fn_->line = lines_->at(line_).number;
        if (proto.outputs.size() == 1 && !handsBack(proto)) fn_->returns = typeOf(proto.outputs[0]);
    }

    for (std::vector<Param>::size_type i = 0; i < proto.inputs.size(); ++i) {
        const Param& parameter = proto.inputs[i];
        const int place = slot(parameter.byReference ? IrPtr : kindOf(parameter.type));
        slots_[function.params[i]] = place;
        if (parameter.type->isMatrix() && !parameter.byReference) handed_.insert(function.params[i]);
        describe(*function.params[i], place);
    }
    if (handsBack(proto)) {
        outBase_ = slot(IrPtr, static_cast<int>(proto.outputs.size()));
    } else if (proto.outputs.size() == 1) {
        fn_->result = kindOf(proto.outputs[0]);
    }
    fn_->paramCount = static_cast<int>(fn_->slots.size());
    if (fn_->result != IrNone) resultSlot_ = slot(fn_->result);

    // The runtime counts the calls in progress and stops a recursion that is too deep, or one that
    // the stack has no room for: the last number is the largest frame this function calls for.
    const int limit = 256 / (static_cast<int>(proto.inputs.size()) + 1);
    std::vector<int> entering;
    entering.push_back(constant(function.id));
    entering.push_back(constant(limit < 1 ? 1 : limit));
    entering.push_back(bytes(proto.name));
    entering.push_back(stack(IrInst::Called));
    call("shm_enter_frame", IrNone, entering);
    const IrBlock::size_type entered = fn_->blocks[block_].size();

    exit_ = newBlock();
    for (Stmt* each : function.body) statement(*each);
    if (line_ > 0) line_ = function.end;
    emit(IrInst::Br, IrNone).target = exit_;

    enter(exit_);
    for (int place : owned_) call("shm_array_release", IrNone, loadLocal(IrPtr, place));
    call("shm_leave", IrNone, constant(function.id));
    const int result = resultSlot_ >= 0 ? loadLocal(fn_->result, resultSlot_) : -1;
    IrInst& ret = emit(IrInst::Ret, fn_->result);
    if (result >= 0) ret.args.push_back(result);
    clearOwned(entered);
}

// A function may return before it has made an array that it gives back.
void IrGen::clearOwned(IrBlock::size_type at) {
    if (owned_.empty()) return;
    enter(0);
    const IrBlock::size_type before = fn_->blocks[0].size();
    line_ = source_->isPrelude ? 0 : source_->proto.line;
    const int none = noArray();
    for (int place : owned_) storeLocal(IrPtr, place, none);
    IrBlock& entry = fn_->blocks[0];
    std::rotate(entry.begin() + static_cast<std::ptrdiff_t>(at), entry.begin() + static_cast<std::ptrdiff_t>(before), entry.end());
}

// ---- builders ----

int IrGen::temp(IrKind kind) {
    fn_->temps.push_back(kind);
    return static_cast<int>(fn_->temps.size()) - 1;
}

int IrGen::slot(IrKind kind, int count) {
    const int first = static_cast<int>(fn_->slots.size());
    fn_->slots.insert(fn_->slots.end(), count, kind);
    fn_->spans.insert(fn_->spans.end(), count, 1);
    fn_->spans[first] = count;
    return first;
}

int IrGen::newBlock() {
    fn_->blocks.emplace_back();
    return static_cast<int>(fn_->blocks.size()) - 1;
}

void IrGen::enter(int block) { block_ = block; }

IrInst& IrGen::emit(IrInst::Op op, IrKind kind) {
    fn_->blocks[block_].emplace_back(op, kind);
    IrInst& inst = fn_->blocks[block_].back();
    if (line_ > 0) {
        inst.file = lines_->at(line_).file;
        inst.line = lines_->at(line_).number;
    }
    return inst;
}

int IrGen::define(IrInst::Op op, IrKind kind, std::int64_t value) {
    const int made = temp(kind);
    IrInst& inst = emit(op, kind);
    inst.dst = made;
    inst.value = value;
    return made;
}

// What follows a jump in the same source block cannot run; it goes to a block of its own.
void IrGen::jump(int block) {
    emit(IrInst::Br, IrNone).target = block;
    enter(newBlock());
}

void IrGen::branch(int condition, int then, int otherwise) {
    IrInst& inst = emit(IrInst::CondBr, IrNone);
    inst.args.push_back(condition);
    inst.target = then;
    inst.otherwise = otherwise;
}

int IrGen::real(double value) {
    const int made = define(IrInst::FConst, IrF64);
    fn_->blocks[block_].back().real = value;
    return made;
}

int IrGen::bytes(const std::string& text) {
    module_->bytes.push_back(text);
    return define(IrInst::Bytes, IrPtr, static_cast<std::int64_t>(module_->bytes.size()) - 1);
}

void IrGen::storeLocal(IrKind kind, int slot, int value) {
    IrInst& inst = emit(IrInst::StoreLocal, kind);
    inst.value = slot;
    inst.args.push_back(value);
}

int IrGen::unary(IrInst::Op op, IrKind kind, int value) {
    const int made = define(op, kind);
    fn_->blocks[block_].back().args.push_back(value);
    return made;
}

// An array of 'rank' dimensions whose extents are in consecutive 64-bit slots.
int IrGen::makeArray(int elementCode, int rank, int extents) {
    const int code = constant(elementCode);
    const int dimensions = constant(rank);
    return call("shm_array_make", IrPtr, code, dimensions, addressOf(extents));
}

int IrGen::call(const std::string& name, IrKind kind, const std::vector<int>& args) {
    const int made = kind == IrNone ? -1 : temp(kind);
    IrInst& inst = emit(IrInst::Call, kind);
    inst.dst = made;
    inst.name = name;
    inst.args = args;
    return made;
}

int IrGen::call(const std::string& name, IrKind kind, int a, int b, int c) {
    std::vector<int> args;
    if (a >= 0) args.push_back(a);
    if (b >= 0) args.push_back(b);
    if (c >= 0) args.push_back(c);
    return call(name, kind, args);
}

// ---- variables ----

// Two variables of one name are never alive together, so they share a slot, which is then the name's.
int IrGen::slotOf(const Symbol& symbol) {
    auto found = slots_.find(&symbol);
    if (found != slots_.end()) return found->second;
    const auto named = named_.find(std::make_pair(symbol.name, symbol.type));
    if (named != named_.end()) return slots_[&symbol] = named->second;

    const int made = symbol.type->isMatrix() ? slot(IrF64, symbol.type->cells()) : slot(kindOf(symbol.type));
    describe(symbol, made);
    return slots_[&symbol] = named_[std::make_pair(symbol.name, symbol.type)] = made;
}

void IrGen::describe(const Symbol& symbol, int slot) {
    if (source_ && source_->isPrelude) return;
    IrVariable variable;
    variable.name = symbol.name;
    variable.type = typeOf(symbol.type);
    variable.slot = slot;
    variable.isReference = symbol.isReference || handed_.count(&symbol) > 0;
    (symbol.isGlobal ? module_->globals : fn_->variables).push_back(variable);
}

int IrGen::read(const Symbol& symbol) {
    const IrKind kind = kindOf(symbol.type);
    if (symbol.isGlobal) return define(IrInst::LoadGlobal, kind, symbol.slot);
    if (!symbol.isReference) return loadLocal(kind, slotOf(symbol));

    return unary(IrInst::LoadMem, kind, loadLocal(IrPtr, slotOf(symbol)));
}

// Where a variable is kept, for a function that is to change it: a global's place, a local's slot, or,
// for one that is itself by reference, the place it was given.
int IrGen::reference(const Symbol& symbol) {
    if (symbol.isGlobal) {
        if (checksGlobals_) {
            const int place = constant(symbol.slot);
            call("shm_globals_ready", IrNone, place, bytes(symbol.name));
        }
        return define(IrInst::AddrGlobal, IrPtr, symbol.slot);
    }
    return symbol.isReference ? loadLocal(IrPtr, slotOf(symbol)) : addressOf(slotOf(symbol));
}

void IrGen::write(const Symbol& symbol, int value) {
    const IrKind kind = kindOf(symbol.type);
    if (symbol.isGlobal) {
        IrInst& inst = emit(IrInst::StoreGlobal, kind);
        inst.value = symbol.slot;
        inst.args.push_back(value);
    } else if (symbol.isReference) {
        const int address = loadLocal(IrPtr, slotOf(symbol));
        IrInst& inst = emit(IrInst::StoreMem, kind);
        inst.args.push_back(address);
        inst.args.push_back(value);
    } else {
        storeLocal(kind, slotOf(symbol), value);
    }
}

}
