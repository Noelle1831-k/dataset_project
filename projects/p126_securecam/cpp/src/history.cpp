#include "app.hpp"

void push_history(State &state) {
    if (static_cast<int>(state.history.size()) >= MAX_HISTORY) {
        state.history.erase(state.history.begin());
    }
    state.history.push_back(state.snapshot());
}

int history_depth(const State &state) {
    return static_cast<int>(state.history.size());
}

std::vector<std::string> do_undo(State &state, const std::vector<std::string> &tokens) {
    std::vector<std::string> out;
    int steps = 0;
    if (tokens.size() == 1) {
        steps = 1;
    } else if (tokens.size() == 2) {
        Bounded parsed = parse_bounded(tokens[1], 0, 1000);
        if (!parsed.ok) {
            out.push_back(parsed.code);
            return out;
        }
        steps = parsed.value;
    } else {
        out.push_back("ERR ARG_COUNT");
        return out;
    }
    int available = history_depth(state);
    int applied = steps;
    if (applied > available) {
        applied = available;
    }
    if (applied == 0) {
        out.push_back("OK UNDO 0");
        return out;
    }
    int keep = available - applied;
    state.restore(state.history[keep]);
    state.history.erase(state.history.begin() + keep, state.history.end());
    out.push_back("OK UNDO " + std::to_string(applied));
    return out;
}

const Snapshot *peek_history(const State &state) {
    if (state.history.empty()) {
        return nullptr;
    }
    return &state.history.back();
}
