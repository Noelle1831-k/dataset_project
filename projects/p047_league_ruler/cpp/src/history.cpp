#include "app.hpp"

void record_op(std::vector<Operation>& ops, const Operation& op) {
    ops.push_back(op);
}

std::string replay(State& state, const std::vector<Operation>& ops) {
    state.budget = state.base_budget;
    reset_runtime(state);
    for (const Operation& op : ops) {
        std::string error = apply_op(state, op);
        if (!error.empty()) {
            return error;
        }
    }
    return "";
}

std::string undo(State& state, std::vector<Operation>& ops, int count) {
    if (count <= 0 || count > static_cast<int>(ops.size())) {
        return "UNDO_RANGE";
    }
    ops.erase(ops.end() - count, ops.end());
    return replay(state, ops);
}
