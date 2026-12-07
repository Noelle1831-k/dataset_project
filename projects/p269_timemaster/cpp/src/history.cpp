#include "app.hpp"

using namespace std;

static const size_t STACK_LIMIT = 200;

void pushHistory(vector<Entry> &stack, State &st, const string &label) {
    Entry entry;
    entry.label = label;
    entry.saved = snapshot(st);
    stack.push_back(entry);
    while (stack.size() > STACK_LIMIT) {
        stack.erase(stack.begin());
    }
}

vector<string> undoHistory(State &st, vector<Entry> &stack) {
    vector<string> lines;
    if (stack.empty()) {
        lines.push_back("ERR UNDO_EMPTY");
        return lines;
    }
    Entry entry = stack.back();
    stack.pop_back();
    restore(st, entry.saved);
    lines.push_back("OK UNDO " + entry.label);
    return lines;
}

void clearHistory(vector<Entry> &stack) {
    while (!stack.empty()) {
        stack.pop_back();
    }
}

int historyDepth(const vector<Entry> &stack) {
    return (int)stack.size();
}
