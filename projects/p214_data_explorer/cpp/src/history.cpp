#include "app.hpp"

History::History() {
    items.reserve(16);
}

void History::record(const Store &store, const std::string &label) {
    HistoryEntry entry;
    entry.snapshot = store.clone();
    entry.label = label;
    items.push_back(entry);
    trim();
}

int History::trim() {
    int removed = 0;
    while (items.size() > MAX_HISTORY) {
        items.erase(items.begin());
        removed += 1;
    }
    return removed;
}

bool History::undo(Store &store, std::string &label) {
    if (items.empty()) {
        return false;
    }
    HistoryEntry &last = items.back();
    label = last.label;
    store = last.snapshot;
    items.pop_back();
    return true;
}

std::size_t History::depth() const {
    return items.size();
}
