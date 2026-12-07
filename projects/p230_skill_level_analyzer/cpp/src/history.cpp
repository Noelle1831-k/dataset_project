#include "app.hpp"

using namespace std;

void History::clear() {
    entries_.clear();
}

bool History::empty() const {
    return entries_.empty();
}

bool History::full() const {
    return static_cast<int>(entries_.size()) >= MAX_HISTORY;
}

int History::depth() const {
    return static_cast<int>(entries_.size());
}

bool History::record_add(const Skill &skill) {
    if (full()) {
        return false;
    }
    HistoryEntry entry;
    entry.kind = "ADD";
    entry.snapshot = skill;
    entries_.push_back(entry);
    return true;
}

bool History::record_update(const Skill &snapshot) {
    if (full()) {
        return false;
    }
    HistoryEntry entry;
    entry.kind = "UPDATE";
    entry.snapshot = snapshot;
    entries_.push_back(entry);
    return true;
}

bool History::record_delete(const Skill &snapshot) {
    if (full()) {
        return false;
    }
    HistoryEntry entry;
    entry.kind = "DEL";
    entry.snapshot = snapshot;
    entries_.push_back(entry);
    return true;
}

bool History::undo(Store &store, string &kind, int &skill_id) {
    if (empty()) {
        return false;
    }
    HistoryEntry entry = entries_.back();
    entries_.pop_back();
    kind = entry.kind;
    skill_id = entry.snapshot.id;
    if (entry.kind == "ADD") {
        Skill discarded;
        store.remove(skill_id, discarded);
    } else if (entry.kind == "UPDATE") {
        store.replace(entry.snapshot);
    } else {
        store.insert(entry.snapshot);
    }
    return true;
}
