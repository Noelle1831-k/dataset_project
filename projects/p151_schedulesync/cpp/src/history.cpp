#include "app.hpp"

#include <string>

using namespace std;

History::History(size_t cap) : entries(), limit(cap == 0 ? 1 : cap) {
}

void History::record(const string &action, long long ident,
                     const Task *before) {
    HistoryEntry entry;
    entry.action = action;
    entry.ident = ident;
    entry.hasBefore = before != nullptr;
    if (before != nullptr) {
        entry.before = before->clone();
    }
    entries.push_back(entry);
    if (entries.size() > limit) {
        entries.erase(entries.begin());
    }
}

bool History::undo(Store &store, string &action, long long &ident) {
    if (entries.empty()) {
        return false;
    }
    HistoryEntry entry = entries.back();
    entries.pop_back();
    action = entry.action;
    ident = entry.ident;
    if (entry.action == "ADD") {
        store.remove(entry.ident);
    } else if (entry.action == "UPDATE" && entry.hasBefore) {
        store.replace(entry.before.clone());
    } else if (entry.action == "DEL" && entry.hasBefore) {
        store.insert(entry.before.clone());
    }
    return true;
}
