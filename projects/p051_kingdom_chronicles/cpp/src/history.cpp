#include "app.hpp"

using namespace std;

void History::push(const string &label, const Store &store) {
    HistoryEntry entry;
    entry.label = label;
    entry.snap = store.snapshot();
    stack.push_back(entry);
}

long long History::size() const {
    return (long long)stack.size();
}

bool History::empty() const {
    return stack.empty();
}

bool History::undo(Store &store, string &label) {
    if (stack.empty()) {
        return false;
    }
    HistoryEntry entry = stack.back();
    stack.pop_back();
    store.restore(entry.snap);
    label = entry.label;
    return true;
}
