// Flow.cpp - 2026-12-27 - G. R. Akhtar
// What the passes of the optimizer ask of a function: where its blocks lead, which block is always passed
// on the way to another, what is alive where, and how often each temporary is assigned and read.
// ISO C++14.
#include "Flow.h"

#include <algorithm>

namespace shalimar {

std::vector<int> exitsOf(const IrBlock& block) {
    std::vector<int> exits;
    for (const IrInst& inst : block) {
        if (inst.op == IrInst::Call) continue;
        for (int to : {inst.target, inst.otherwise})
            if (to >= 0 && std::find(exits.begin(), exits.end(), to) == exits.end()) exits.push_back(to);
    }
    return exits;
}

Graph::Graph(const IrFunction& function)
    : after(function.blocks.size()), before(function.blocks.size()), above(function.blocks.size(), -1) {
    const int count = static_cast<int>(function.blocks.size());
    for (int b = 0; b < count; ++b) after[b] = exitsOf(function.blocks[b]);

    // The blocks in the order a walk leaves them, turned round: each comes after those that lead to it,
    // but for the jumps back.
    std::vector<int> state(count, 0), stack(1, 0), left;
    state[0] = 1;
    while (!stack.empty()) {
        const int b = stack.back();
        if (state[b] - 1 < static_cast<int>(after[b].size())) {   // the last way out first: the first then follows its block
            const int to = after[b][after[b].size() - state[b]++];
            if (!state[to]) { state[to] = 1; stack.push_back(to); }
        } else {
            left.push_back(b);
            stack.pop_back();
        }
    }
    order.assign(left.rbegin(), left.rend());
    for (int b : order)
        for (int to : after[b]) before[to].push_back(b);

    std::vector<int> rank(count, -1);
    for (std::vector<int>::size_type i = 0; i < order.size(); ++i) rank[order[i]] = static_cast<int>(i);
    above[0] = 0;
    for (bool changed = true; changed;) {
        changed = false;
        for (int b : order) {
            if (b == 0) continue;
            int found = -1;
            for (int from : before[b]) {
                if (above[from] < 0) continue;
                int other = from;
                while (found >= 0 && found != other) {
                    while (rank[other] > rank[found]) other = above[other];
                    while (rank[found] > rank[other]) found = above[found];
                }
                found = other;
            }
            if (found != above[b]) { above[b] = found; changed = true; }
        }
    }
    above[0] = -1;
}

bool Graph::isAbove(int upper, int lower) const {
    for (int b = lower; b >= 0; b = above[b])
        if (b == upper) return true;
    return false;
}

Liveness::Liveness(const IrFunction& function, const Graph& graph) {
    const std::vector<bool> none(function.temps.size(), false);
    const int count = static_cast<int>(function.blocks.size());
    in.assign(count, none);
    out.assign(count, none);
    std::vector<std::vector<bool>> reads(count, none), writes(count, none);
    for (int b = 0; b < count; ++b) {
        for (const IrInst& inst : function.blocks[b]) {
            for (int arg : inst.args)
                if (!writes[b][arg]) reads[b][arg] = true;
            if (inst.dst >= 0) writes[b][inst.dst] = true;
        }
    }
    for (bool changed = true; changed;) {
        changed = false;
        for (std::vector<int>::size_type i = graph.order.size(); i-- > 0;) {
            const int b = graph.order[i];
            for (int to : graph.after[b])
                for (std::vector<bool>::size_type t = 0; t < none.size(); ++t)
                    if (in[to][t] && !out[b][t]) out[b][t] = true;
            for (std::vector<bool>::size_type t = 0; t < none.size(); ++t) {
                const bool wanted = reads[b][t] || (out[b][t] && !writes[b][t]);
                if (wanted && !in[b][t]) { in[b][t] = true; changed = true; }
            }
        }
    }
}

Counts::Counts(const IrFunction& function) : assigned(function.temps.size(), 0), read(function.temps.size(), 0) {
    for (const IrBlock& block : function.blocks) {
        for (const IrInst& inst : block) {
            for (int arg : inst.args) ++read[arg];
            if (inst.dst >= 0) ++assigned[inst.dst];
        }
    }
    for (std::vector<int>::size_type i = 0; i < function.holders.size() && static_cast<int>(i) < function.paramCount; ++i)
        if (function.holders[i] >= 0) ++assigned[function.holders[i]];
}

std::vector<Loop> loopsOf(const IrFunction& function, const Graph& graph) {
    std::vector<Loop> loops;
    const int count = static_cast<int>(function.blocks.size());
    for (int head : graph.order) {
        Loop loop;
        loop.head = head;
        loop.holds.assign(count, false);
        std::vector<int> pending;
        for (int from : graph.before[head])
            if (graph.isAbove(head, from)) pending.push_back(from);
        if (pending.empty()) continue;
        loop.holds[head] = true;
        loop.blocks.push_back(head);
        while (!pending.empty()) {
            const int b = pending.back();
            pending.pop_back();
            if (loop.holds[b]) continue;
            loop.holds[b] = true;
            loop.blocks.push_back(b);
            pending.insert(pending.end(), graph.before[b].begin(), graph.before[b].end());
        }
        loops.push_back(loop);
    }
    std::stable_sort(loops.begin(), loops.end(), [](const Loop& a, const Loop& b) { return a.blocks.size() < b.blocks.size(); });
    return loops;
}

bool isPure(const IrInst& inst) {
    switch (inst.op) {
    case IrInst::Const: case IrInst::FConst: case IrInst::Bytes: case IrInst::AddrLocal: case IrInst::AddrGlobal:
    case IrInst::Sext: case IrInst::Trunc: case IrInst::Copy: case IrInst::Div: case IrInst::Rem:
    case IrInst::And: case IrInst::Or: case IrInst::Eq: case IrInst::Ne: case IrInst::Lt: case IrInst::Gt:
    case IrInst::Le: case IrInst::Ge: case IrInst::Below: case IrInst::FAdd: case IrInst::FSub: case IrInst::FMul:
    case IrInst::FDiv: case IrInst::FAbs: case IrInst::FSqrt: case IrInst::FMax: case IrInst::FMin:
    case IrInst::ToReal: case IrInst::ToInt: case IrInst::Address: case IrInst::Symbol: case IrInst::StackPtr:
        return true;
    case IrInst::Add: case IrInst::Sub: case IrInst::Mul:
        return inst.target < 0;
    default:
        return false;
    }
}

int newTemp(IrFunction& function, IrKind kind) {
    function.temps.push_back(kind);
    return static_cast<int>(function.temps.size()) - 1;
}

int newBlock(IrFunction& function) {
    function.blocks.emplace_back();
    return static_cast<int>(function.blocks.size()) - 1;
}

namespace {

void redirect(IrFunction& function, const std::vector<int>& to) {
    for (IrBlock& block : function.blocks) {
        for (IrInst& inst : block) {
            if (inst.op == IrInst::Call) continue;
            if (inst.target >= 0) inst.target = to[inst.target];
            if (inst.otherwise >= 0) inst.otherwise = to[inst.otherwise];
        }
    }
}

// Whether a block does nothing but jump to another.
int onlyJumps(const IrFunction& function, int b) {
    const IrBlock& block = function.blocks[b];
    return block.size() == 1 && block[0].op == IrInst::Br && block[0].target != b ? block[0].target : -1;
}

}

void tidy(IrFunction& function) {
    const int count = static_cast<int>(function.blocks.size());
    std::vector<int> to(count);
    for (int b = 0; b < count; ++b) {
        int end = b;
        for (int steps = 0; steps < count && onlyJumps(function, end) >= 0; ++steps) end = onlyJumps(function, end);
        to[b] = end;
    }
    redirect(function, to);
    for (IrBlock& block : function.blocks) {
        IrInst& last = block.back();
        if (last.op != IrInst::CondBr || last.target != last.otherwise) continue;
        last.op = IrInst::Br;
        last.args.clear();
        last.otherwise = -1;
    }

    // A block that one other alone leads to, by a jump, is the rest of that block.
    {
        const Graph graph(function);
        std::vector<bool> joined(count, false);
        for (int b : graph.order) {
            if (joined[b]) continue;
            IrBlock& block = function.blocks[b];
            while (block.back().op == IrInst::Br) {
                const int next = block.back().target;
                if (next == 0 || next == b || graph.before[next].size() != 1) break;
                block.pop_back();
                IrBlock& rest = function.blocks[next];
                block.insert(block.end(), rest.begin(), rest.end());
                rest.clear();
                rest.emplace_back(IrInst::Stop, IrNone);
                joined[next] = true;
            }
        }
    }

    const Graph graph(function);
    std::vector<int> kept;
    for (int pass = 0; pass < 2; ++pass)
        for (int b : graph.order)
            if ((b != 0 && function.blocks[b].back().op == IrInst::Stop) == (pass == 1)) kept.push_back(b);
    std::vector<IrBlock> blocks;
    std::fill(to.begin(), to.end(), -1);
    for (int b : kept) {
        to[b] = static_cast<int>(blocks.size());
        blocks.push_back(std::move(function.blocks[b]));
    }
    function.blocks.swap(blocks);
    redirect(function, to);
}

}
