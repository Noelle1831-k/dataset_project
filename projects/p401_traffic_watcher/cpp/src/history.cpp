#include "app.hpp"

using namespace std;

static const size_t MAX_HISTORY = 256;

bool History::empty() const {
    return entries.empty();
}

int History::depth() const {
    return static_cast<int>(entries.size());
}

void History::trim() {
    while (entries.size() > MAX_HISTORY) {
        entries.erase(entries.begin());
    }
}

void History::record(const string &action, const Store &store) {
    Entry entry;
    entry.action = action;
    entry.state = store.snapshot();
    entries.push_back(entry);
    trim();
}

bool History::undo(Store &store, string &action) {
    if (entries.empty()) {
        return false;
    }
    Entry entry = entries.back();
    entries.pop_back();
    store.restore(entry.state);
    action = entry.action;
    return true;
}

void History::clear() {
    entries.clear();
}
