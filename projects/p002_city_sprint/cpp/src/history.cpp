#include "app.hpp"

namespace city {

void History::clear() {
    entries.clear();
}

void History::record(const RaceState &state, const std::string &kind) {
    if (entries.size() >= 32) {
        entries.erase(entries.begin());
    }
    HistoryEntry entry;
    entry.kind = kind;
    entry.snapshot = store::copyState(state);
    entries.push_back(entry);
}

std::string History::undo(RaceState &state) {
    if (entries.empty()) {
        return "";
    }
    HistoryEntry entry = entries.back();
    entries.pop_back();
    store::restoreState(state, entry.snapshot);
    return entry.kind;
}

std::size_t History::size() const {
    return entries.size();
}

bool History::isEmpty() const {
    return entries.empty();
}

}
