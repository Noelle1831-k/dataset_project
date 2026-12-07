#include "app.hpp"

void pushEntry(Journal &journal, const std::string &kind, const std::string &id, const Record *prev) {
    HistoryEntry entry;
    entry.kind = kind;
    entry.id = id;
    entry.hasPrev = prev != NULL;
    if (prev != NULL) {
        entry.prev = *prev;
    }
    journal.push_back(entry);
    if (journal.size() > 4096) {
        journal.erase(journal.begin());
    }
}

int undo(Store &storePtr, Journal &journal, long long n) {
    int applied = 0;
    while (applied < n && !journal.empty()) {
        HistoryEntry entry = journal.back();
        journal.pop_back();
        if (entry.kind == "ADD") {
            Record *removed = storePtr.remove(entry.id);
            delete removed;
        } else if (entry.kind == "UPD") {
            Record *rec = storePtr.find(entry.id);
            if (rec != NULL && entry.hasPrev) {
                rec->covered = entry.prev.covered;
            }
        } else {
            if (entry.hasPrev) {
                storePtr.insert(entry.prev);
            }
        }
        applied += 1;
    }
    return applied;
}
