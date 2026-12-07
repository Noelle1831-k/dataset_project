#include "app.hpp"

static const int MAX_HISTORY = 64;

int history_count(const std::vector<MatchState> &stack) {
    return (int)stack.size();
}

bool history_available(const std::vector<MatchState> &stack) {
    return stack.size() > 0;
}

void push_snapshot(MatchState &state, std::vector<MatchState> &stack) {
    if ((int)stack.size() >= MAX_HISTORY) {
        stack.erase(stack.begin());
    }
    stack.push_back(state);
}

std::string undo_match(MatchState &state, std::vector<MatchState> &stack) {
    if (!state.ready) {
        return "NOINIT";
    }
    if (!history_available(stack)) {
        return "UNDO";
    }
    MatchState saved = stack.back();
    stack.pop_back();
    reset_state(state, saved);
    return "";
}

void reset_history(std::vector<MatchState> &stack) {
    stack.clear();
}
