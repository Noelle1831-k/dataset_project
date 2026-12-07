#include "app.hpp"

using namespace std;

static const size_t MAX_HISTORY = 4096;

void pushAction(vector<Action> &stack, const Action &act) {
    stack.push_back(act);
    while (stack.size() > MAX_HISTORY) {
        stack.erase(stack.begin());
    }
}

int historyDepth(const vector<Action> &stack) {
    return (int)stack.size();
}

int undoLast(vector<Action> &stack, Store &st) {
    if (stack.empty()) {
        return 0;
    }
    Action act = stack.back();
    stack.pop_back();
    if (!restoreAction(st, act)) {
        return 0;
    }
    return 1;
}

vector<Action> snapshotActions(const vector<Action> &stack, int limit) {
    vector<Action> out;
    if (limit <= 0) {
        return out;
    }
    size_t total = stack.size();
    size_t start = 0;
    if ((size_t)limit < total) {
        start = total - (size_t)limit;
    }
    for (size_t i = start; i < total; i++) {
        out.push_back(stack[i]);
    }
    return out;
}

void clearHistory(vector<Action> &stack) {
    stack.clear();
}
