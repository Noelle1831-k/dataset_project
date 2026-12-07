#include "app.hpp"

using namespace std;

History::History(size_t cap) {
    limit = cap;
}

size_t History::size() const {
    return stack.size();
}

void History::push(const Store &store) {
    stack.push_back(store);
    while (stack.size() > limit) {
        stack.erase(stack.begin());
    }
}

void History::drop() {
    if (!stack.empty()) {
        stack.pop_back();
    }
}

int History::rollback(Store &store, int steps) {
    int used = 0;
    while (used < steps && !stack.empty()) {
        store = stack.back();
        stack.pop_back();
        used += 1;
    }
    return used;
}

vector<string> do_undo(Store &store, History &history,
                       const vector<string> &tokens, bool &changed) {
    changed = false;
    if (!parse_count(tokens, 1, 2)) {
        return {ERR_ARGS};
    }
    int steps = 1;
    if (tokens.size() == 2) {
        if (!parse_integer(tokens[1], steps)) {
            return {ERR_NUM};
        }
    }
    if (!in_range(steps, 1, 32)) {
        return {ERR_RANGE};
    }
    if (history.size() == 0) {
        return {ERR_EMPTY};
    }
    int used = history.rollback(store, steps);
    changed = true;
    return {"OK UNDO " + to_string(used)};
}
