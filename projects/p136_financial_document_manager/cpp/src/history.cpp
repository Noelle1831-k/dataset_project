#include "app.hpp"

HistoryEntry::HistoryEntry(const std::vector<Document> &state, const std::string &action,
                           const std::string &target) {
    snapshot = state;
    label = action;
    docId = target;
}

void History::record(Store &store, const std::string &label, const std::string &docId) {
    if (static_cast<int>(entries.size()) >= LIMIT) {
        entries.erase(entries.begin());
    }
    entries.push_back(HistoryEntry(store.snapshot(), label, docId));
}

std::string History::undo(Store &store) {
    if (entries.empty()) {
        return "ERR EMPTY";
    }
    HistoryEntry entry = entries.back();
    entries.pop_back();
    store.restore(entry.snapshot);
    return "OK UNDO " + entry.label + " " + entry.docId;
}
