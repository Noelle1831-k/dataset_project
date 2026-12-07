#include "app.hpp"

using namespace std;

void History::push(const State &state) {
    stack.push_back(state.scales);
    if (static_cast<int>(stack.size()) > MAX_HISTORY) {
        stack.erase(stack.begin());
    }
}

bool History::undo(State &state) {
    if (stack.empty()) {
        return false;
    }
    vector<Scale> snapshot = stack.back();
    stack.pop_back();
    state.scales = snapshot;
    return true;
}

int History::depth() const {
    return static_cast<int>(stack.size());
}

void History::clear() {
    stack.clear();
}

string undo_command(State &state, History &hist, Request &req) {
    if (!req.arity(1)) {
        return "ERR SYNTAX";
    }
    if (!hist.undo(state)) {
        return "ERR EMPTY_HISTORY";
    }
    return "OK UNDO " + to_string(hist.depth());
}
