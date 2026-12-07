#include "common.hpp"
using namespace std;
using namespace engine;

void JournalLog::recordAdd(const Trip &trip) {
    entries_.push_back(Entry{"add", trip.id, nullopt});
}

void JournalLog::recordUpdate(const Trip &before) {
    entries_.push_back(Entry{"update", before.id, before});
}

void JournalLog::recordRemove(const Trip &before) {
    entries_.push_back(Entry{"remove", before.id, before});
}

size_t JournalLog::depth() const {
    return entries_.size();
}

Status JournalLog::rollback(Registry &registry, int steps) {
    if (steps < 1 || static_cast<size_t>(steps) > entries_.size()) return Status::Empty;
    for (int index = 0; index < steps; ++index) {
        Entry entry = entries_.back();
        entries_.pop_back();
        if (entry.kind == "add") registry.restore(entry.tripId, nullopt);
        else registry.restore(entry.tripId, entry.snapshot);
    }
    return Status::Ok;
}
