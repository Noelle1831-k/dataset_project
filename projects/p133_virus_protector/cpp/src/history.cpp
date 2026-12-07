#include "app.hpp"

using namespace std;

void History::recordCreate(const string &ident) {
    JournalEntry entry;
    entry.created = true;
    entry.ident = ident;
    entries.push_back(entry);
}

void History::recordChange(const Threat &threat) {
    JournalEntry entry;
    entry.created = false;
    entry.ident = threat.ident;
    entry.before = threat;
    entries.push_back(entry);
}

bool History::canUndo(int count) const {
    if (count < 1) {
        return false;
    }
    return static_cast<int>(entries.size()) >= count;
}

bool History::undo(Store &store, int count) {
    if (!canUndo(count)) {
        return false;
    }
    for (int step = 0; step < count; step += 1) {
        JournalEntry entry = entries.back();
        entries.pop_back();
        if (entry.created) {
            store.drop(entry.ident);
        } else {
            store.restore(entry.before);
        }
    }
    return true;
}
