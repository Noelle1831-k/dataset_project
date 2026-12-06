#include "app.hpp"

using namespace std;

namespace scm {

void push_snapshot(vector<Colony> &stack, const Colony &colony) {
    if (stack.size() >= static_cast<size_t>(MAX_HISTORY)) {
        stack.erase(stack.begin());
    }
    stack.push_back(colony);
}

bool restore_snapshot(vector<Colony> &stack, Colony &out) {
    if (stack.empty()) {
        return false;
    }
    out = stack.back();
    stack.pop_back();
    return true;
}

void clear_history(vector<Colony> &stack) {
    stack.clear();
}

size_t history_depth(const vector<Colony> &stack) {
    return stack.size();
}

string undo_result(const Colony &colony, const vector<Colony> &stack) {
    string line = "UNDO turn=" + to_string(colony.turn)
        + " structures=" + to_string(colony.structures.size())
        + " depth=" + to_string(history_depth(stack));
    return line;
}

}
