#include "common.hpp"

using namespace std;

namespace engine {

i64 Journal::depth() const {
    return static_cast<i64>(entries_.size());
}

void Journal::recordRegister(const string &scanId) {
    JournalEntry entry;
    entry.kind = JournalKind::Register;
    entry.scanId = scanId;
    entries_.push_back(entry);
}

void Journal::recordUpdate(const string &scanId, i64 prevRisk,
                           const string &prevStatus) {
    JournalEntry entry;
    entry.kind = JournalKind::Update;
    entry.scanId = scanId;
    entry.prevRisk = prevRisk;
    entry.prevStatus = prevStatus;
    entries_.push_back(entry);
}

void Journal::recordRemove(const Entity &entity) {
    JournalEntry entry;
    entry.kind = JournalKind::Remove;
    entry.scanId = entity.scanId;
    entry.snapshot = entity;
    entries_.push_back(entry);
}

i64 Journal::rollback(i64 count, Registry &registry) {
    i64 restored = 0;
    for (i64 step = 0; step < count; step += 1) {
        JournalEntry entry = entries_.back();
        entries_.pop_back();
        if (entry.kind == JournalKind::Register) {
            Entity ignored;
            registry.remove(entry.scanId, ignored);
        } else if (entry.kind == JournalKind::Update) {
            Entity current;
            if (registry.get(entry.scanId, current)) {
                current.risk = entry.prevRisk;
                current.status = entry.prevStatus;
                registry.replace(current);
            }
        } else {
            registry.add(entry.snapshot);
        }
        restored += 1;
    }
    return restored;
}

}  // namespace engine
