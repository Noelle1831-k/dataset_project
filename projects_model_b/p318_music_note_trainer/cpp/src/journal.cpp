#include "common.hpp"

namespace engine {

void JournalLog::record_create(const std::string& eid) {
    JournalEntry entry;
    entry.kind = JournalKind::Create;
    entry.eid = eid;
    entry.latency_size = 0;
    entries_.push_back(entry);
}

void JournalLog::record_answer(const std::string& eid, const Exercise& snapshot,
                               i64 latency_size) {
    JournalEntry entry;
    entry.kind = JournalKind::Answer;
    entry.eid = eid;
    entry.snapshot = snapshot;
    entry.latency_size = latency_size;
    entries_.push_back(entry);
}

std::size_t JournalLog::length() const {
    return entries_.size();
}

i64 JournalLog::replay_rollback(Registry& registry, i64 steps) {
    i64 reverted = 0;
    for (i64 step = 0; step < steps; ++step) {
        if (entries_.empty()) {
            break;
        }
        JournalEntry entry = entries_.back();
        entries_.pop_back();
        if (entry.kind == JournalKind::Create) {
            reg_remove(registry, entry.eid);
        } else {
            reg_truncate_latency(registry, entry.latency_size);
            reg_restore(registry, entry.snapshot);
        }
        ++reverted;
    }
    return reverted;
}

}  // namespace engine
