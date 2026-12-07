#include "app.hpp"

using namespace std;

History::History() {
}

void History::clear() {
    stack.clear();
}

void History::push(const Squadron &sq) {
    if (static_cast<int>(stack.size()) >= HISTORY_LIMIT) {
        stack.erase(stack.begin());
    }
    stack.push_back(sq.snapshot());
}

bool History::undo(Squadron &sq) {
    if (stack.empty()) {
        return false;
    }
    Snapshot last = stack.back();
    stack.pop_back();
    sq.restore(last);
    return true;
}

int History::depth() const {
    return static_cast<int>(stack.size());
}

string cmd_undo(Squadron &sq, History &hist) {
    if (!sq.active) {
        return "ERR NO_INIT";
    }
    if (!hist.undo(sq)) {
        return "ERR NO_UNDO";
    }
    return "OK UNDO " + to_string(sq.count()) + " " + to_string(sq.credits);
}
