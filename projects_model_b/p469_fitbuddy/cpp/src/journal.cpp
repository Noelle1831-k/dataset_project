#include "common.hpp"

using namespace std;
using namespace engine;

void JournalLog::record(const string &kind, const string &uid, const User *before) {
    JournalEntry entry;
    entry.kind = kind;
    entry.uid = uid;
    entry.hasBefore = before != nullptr;
    if (before != nullptr) {
        entry.before = *before;
    }
    entries_.push_back(entry);
}

size_t JournalLog::size() const {
    return entries_.size();
}

i64 JournalLog::rollback(UserRegistry &registry, i64 requested) {
    if (entries_.empty()) {
        throw EngineError(Status::Empty, "EMPTY", "journal");
    }
    i64 available = static_cast<i64>(entries_.size());
    i64 applied = min(requested, available);
    for (i64 step = 0; step < applied; step += 1) {
        JournalEntry entry = entries_.back();
        entries_.pop_back();
        if (entry.hasBefore) {
            registry.put(entry.before);
        } else {
            registry.remove(entry.uid);
        }
    }
    return applied;
}
