#include "app.hpp"

HistoryEntry::HistoryEntry(const std::string &act, const Quest *snapshot, const std::string &id)
    : action(act), before(), qid(id), hasBefore(false) {
    if (snapshot != NULL) {
        before = snapshot->clone();
        hasBefore = true;
    }
}

History::History() {
}

void History::clear() {
    entries.clear();
}

int History::depth() const {
    return static_cast<int>(entries.size());
}

void History::record(const std::string &action, const Quest *before, const std::string &qid) {
    entries.push_back(HistoryEntry(action, before, qid));
}

bool History::undo(Store &store, std::string &action, std::string &qid) {
    if (entries.empty()) {
        return false;
    }
    HistoryEntry entry = entries.back();
    entries.pop_back();
    action = entry.action;
    qid = entry.qid;
    if (entry.action == "ADD") {
        store.remove(entry.qid);
        return true;
    }
    if (entry.action == "UPDATE" || entry.action == "DELETE") {
        store.put(entry.before);
        return true;
    }
    return false;
}
