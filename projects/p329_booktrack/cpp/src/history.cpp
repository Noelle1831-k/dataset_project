#include "app.hpp"

using namespace std;

History::History(int history_limit) : limit(history_limit) {}

void History::record(const Snapshot &snapshot) {
    stack.push_back(snapshot);
    if (static_cast<int>(stack.size()) > limit) {
        stack.erase(stack.begin());
    }
}

int History::depth() const {
    return static_cast<int>(stack.size());
}

int History::undo(Store &store) {
    if (stack.empty()) {
        return -1;
    }
    Snapshot snapshot = stack.back();
    stack.pop_back();
    store.restore(snapshot);
    return static_cast<int>(stack.size());
}

vector<string> undo_state(Store &store, History &history) {
    int depth = history.undo(store);
    if (depth < 0) {
        return vector<string>{"ERR EMPTY"};
    }
    return vector<string>{"OK UNDO " + to_string(depth)};
}
