#include "common.hpp"

using namespace std;
using namespace engine;

bool Journal::has_capacity() const {
    return entries_.size() < MAX_JOURNAL;
}

Snapshot Journal::capture(const Team &team) const {
    Snapshot saved;
    saved.team = team.team;
    saved.score = team.score;
    saved.ticks = team.ticks;
    saved.updates = team.updates;
    return saved;
}

bool Journal::append(const Snapshot &snapshot) {
    if (entries_.size() >= MAX_JOURNAL) {
        return false;
    }
    entries_.push_back(snapshot);
    return true;
}

size_t Journal::history() const {
    return entries_.size();
}

Status Journal::rollback(Registry &registry, i64 steps, i64 &count) {
    if (steps > static_cast<i64>(entries_.size())) {
        count = static_cast<i64>(entries_.size());
        return Status::Empty;
    }
    for (i64 index = 0; index < steps; ++index) {
        const Snapshot saved = entries_.back();
        entries_.pop_back();
        registry.restore(saved);
    }
    count = steps;
    return Status::Ok;
}
