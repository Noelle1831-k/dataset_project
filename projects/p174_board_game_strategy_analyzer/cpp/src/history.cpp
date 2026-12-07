#include "app.hpp"

static const size_t HISTORY_LIMIT = 256;

void History::clear() {
    entries.clear();
}

int History::depth() const {
    return static_cast<int>(entries.size());
}

void History::push(char kind, const Snapshot &snap) {
    HistoryEntry entry;
    entry.kind = kind;
    entry.snap = snap;
    entries.push_back(entry);
    while (entries.size() > HISTORY_LIMIT) {
        entries.erase(entries.begin());
    }
}

int History::undo(int steps, Store &store) {
    int applied = 0;
    while (applied < steps && !entries.empty()) {
        HistoryEntry entry = entries.back();
        entries.pop_back();
        if (entry.kind == 'A') {
            store.remove(entry.snap.sid);
        } else {
            Strategy *existing = store.get(entry.snap.sid);
            if (existing == NULL) {
                Strategy fresh(entry.snap.sid, entry.snap.name, entry.snap.lane, entry.snap.power);
                fresh.restore(entry.snap);
                store.insert(fresh);
            } else {
                existing->restore(entry.snap);
            }
        }
        applied += 1;
    }
    return applied;
}
