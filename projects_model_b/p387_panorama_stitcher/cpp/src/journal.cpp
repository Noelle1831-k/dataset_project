#include "common.hpp"

namespace engine {

JournalLog::JournalLog(Registry& registry) : registry_(registry) {
    entries_.push_back(registry_.snapshot());
}

int JournalLog::depth() const {
    return static_cast<int>(entries_.size()) - 1;
}

void JournalLog::record() {
    entries_.push_back(registry_.snapshot());
}

Status JournalLog::rollback(i64 steps) {
    if (steps < 1) {
        return Status::BadArg;
    }
    if (steps > static_cast<i64>(depth())) {
        return Status::NoHistory;
    }
    for (i64 i = 0; i < steps; ++i) {
        entries_.pop_back();
    }
    ++replays_;
    registry_.restore(entries_.back());
    return Status::Ok;
}

std::string JournalLog::describe(i64 steps) const {
    return "OK ROLLBACK steps=" + std::to_string(steps) +
           " depth=" + std::to_string(depth()) +
           " frames=" + std::to_string(registry_.frameCount()) +
           " projects=" + std::to_string(registry_.projectCount());
}

} // namespace engine
