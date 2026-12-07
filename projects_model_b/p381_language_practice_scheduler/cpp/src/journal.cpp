#include "common.hpp"
using namespace std;
using namespace engine;

void Journal::record_register(i64 sid) {
    JournalEntry entry;
    entry.kind = "register";
    entry.sid = sid;
    entries_.push_back(entry);
}

void Journal::record_log(const Session &snapshot) {
    JournalEntry entry;
    entry.kind = "log";
    entry.sid = snapshot.sid;
    entry.has_snapshot = true;
    entry.snapshot = snapshot;
    entries_.push_back(entry);
}

void Journal::record_remove(const Session &snapshot) {
    JournalEntry entry;
    entry.kind = "remove";
    entry.sid = snapshot.sid;
    entry.has_snapshot = true;
    entry.snapshot = snapshot;
    entries_.push_back(entry);
}

size_t Journal::size() const {
    return entries_.size();
}

i64 Journal::undo(Registry &registry, i64 steps) {
    if (entries_.empty()) {
        throw EngineError(Status::Empty, "EMPTY");
    }
    if (steps < 0 || steps > static_cast<i64>(entries_.size())) {
        throw EngineError(Status::BadArg, "RANGE");
    }
    i64 undone = 0;
    while (undone < steps) {
        JournalEntry entry = entries_.back();
        entries_.pop_back();
        if (entry.kind == "register") {
            if (registry.find(entry.sid) != nullptr) {
                registry.remove_session(entry.sid);
            }
        } else if (entry.has_snapshot) {
            registry.restore(entry.snapshot);
        }
        ++undone;
    }
    return undone;
}
