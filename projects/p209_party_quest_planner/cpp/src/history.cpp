#include "app.hpp"

using namespace std;

void History::push(const State &state) {
    if ((int)stack.size() >= MAX_HISTORY) {
        stack.erase(stack.begin());
    }
    stack.push_back(state);
}

bool History::undo(State &state) {
    if (stack.empty()) {
        return false;
    }
    state = stack.back();
    stack.pop_back();
    return true;
}

vector<string> cmdUndo(State &state, History &hist,
                       const vector<string> &tokens) {
    if (tokens.size() != 1) {
        return vector<string>{"ERR SYNTAX"};
    }
    if (!hist.undo(state)) {
        return vector<string>{"ERR EMPTY_HISTORY"};
    }
    return vector<string>{"OK UNDO TICK " + to_string(state.tick)};
}
