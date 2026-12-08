#include "common.hpp"

using namespace std;
using namespace engine;

JournalLog::JournalLog(size_t depth) : depth_(depth) {}

void JournalLog::capture(const Registry& registry) {
    entries_.push_back(registry.snapshot());
    while (entries_.size() > depth_) {
        entries_.pop_front();
    }
}

size_t JournalLog::size() const {
    return entries_.size();
}

i64 JournalLog::peek_turn() const {
    if (entries_.empty()) {
        return -1;
    }
    const RegistrySnapshot& snap = entries_.back();
    return snap.has_campaign ? snap.campaign.turn : -1;
}

ReplayResult JournalLog::replay(Registry& registry, i64 steps) {
    ReplayResult result;
    if (entries_.empty()) {
        result.status = Status::Empty;
        result.code = "ERR EMPTY";
        return result;
    }
    if (steps > static_cast<i64>(entries_.size())) {
        result.status = Status::Empty;
        result.code = "ERR EMPTY depth=" + to_string(static_cast<i64>(entries_.size()));
        return result;
    }
    const RegistrySnapshot& target = entries_[entries_.size() - static_cast<size_t>(steps)];
    registry.restore(target);
    for (i64 i = 0; i < steps; ++i) {
        entries_.pop_back();
    }
    result.status = Status::Ok;
    result.turn = target.has_campaign ? target.campaign.turn : 0;
    return result;
}
