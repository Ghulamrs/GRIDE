// Keeping.cpp - 2026-12-27 - G. R. Akhtar
// Which arrays a function may give back when it returns: those that nothing else can still hold.
// ISO C++14.
#include "Keeping.h"

namespace shalimar {

bool keepsRoom(const Type* row, const Function* function) {
    return row->isArray() && row->scalar() == Type::charType() && !(function && function->isPrelude);
}

bool isNew(const Expr& node) {
    if (node.kind != Expr::ArrayLit) return false;
    for (const Expr* item : node.items) {
        const bool isMade = item->kind == Expr::StrLit || item->kind == Expr::Binary || item->kind == Expr::Convert || isNew(*item);
        if (item->type && item->type->isArray() && item->kind != Expr::Blank && !isMade) return false;
    }
    return true;
}

void Keeping::find(const Program& program, bool hasPrelude) {
    for (const Function* each : program.functions) functions_[&each->proto] = each;
    for (const Function* each : program.functions)
        if (hasPrelude || !each->isPrelude) block(*each, each->body);

    for (bool changed = true; changed;) {
        changed = false;
        for (const Passed& each : passed_)
            if (isKept(*each.to, *each.to->params[each.input])) changed = kept_[each.from].insert(each.name).second || changed;
    }
}

bool Keeping::isKept(const Function& function, const Symbol& symbol) const {
    const auto found = kept_.find(&function);
    return found != kept_.end() && found->second.count(nameOf(symbol)) != 0;
}

bool Keeping::keepsInput(const Expr& call, std::vector<Expr*>::size_type input) const {
    const Prototype& proto = *call.callee;
    if (proto.isForeign) return !proto.isBridged() && !call.isQualified;
    const auto called = functions_.find(&proto);
    return called == functions_.end() || isKept(*called->second, *called->second->params[input]);
}

void Keeping::block(const Function& function, const Block& body) {
    for (const Stmt* each : body) statement(function, *each);
}

void Keeping::statement(const Function& function, const Stmt& node) {
    for (const Expr* each : {node.target, node.value, node.start, node.end, node.step}) expression(function, each);
    for (const Expr* each : node.items) expression(function, each);
    for (const Branch& arm : node.branches) {
        expression(function, arm.condition);
        block(function, arm.body);
    }
    block(function, node.body);

    const bool isRow = node.target && node.target->kind == Expr::Index && node.target->type->isArray();
    if (isRow && !keepsRoom(node.target->type, &function)) {
        keep(function, *node.target);
        if (node.kind == Stmt::Assign) keep(function, *node.value);
    }
    if (node.kind == Stmt::Assign && node.creates && node.value->kind == Expr::ArrayLit && !isNew(*node.value)) {
        kept_[&function].insert(nameOf(*node.symbol));
        keep(function, *node.value);
    }
}

void Keeping::expression(const Function& function, const Expr* node) {
    if (!node) return;
    expression(function, node->left);
    expression(function, node->right);
    for (const Expr* each : node->items) expression(function, each);
    if (node->kind != Expr::Call || !node->callee || node->isOmitted) return;

    const auto called = functions_.find(node->callee);
    for (std::vector<Expr*>::size_type i = 0; i < node->items.size(); ++i) {
        const Expr& given = *node->items[i];
        if (!given.type || !given.type->isArray()) continue;
        if (called == functions_.end()) {
            if (keepsInput(*node, i)) keep(function, given);
            continue;
        }
        std::vector<const Symbol*> found;
        holders(given, found);
        for (const Symbol* each : found) passed_.push_back({called->second, i, &function, nameOf(*each)});
    }
}

void Keeping::keep(const Function& function, const Expr& node) {
    std::vector<const Symbol*> found;
    holders(node, found);
    for (const Symbol* each : found) kept_[&function].insert(nameOf(*each));
}

// The variables whose arrays an expression is, or holds: v, m of m[1], and both in { v, m[1] }.
void Keeping::holders(const Expr& node, std::vector<const Symbol*>& found) {
    if (!node.type || !node.type->isArray()) return;
    if (node.kind == Expr::Var && node.symbol) found.push_back(node.symbol);
    if (node.kind == Expr::Index) holders(*node.left, found);
    if (node.kind == Expr::ArrayLit)
        for (const Expr* each : node.items) holders(*each, found);
}

}
