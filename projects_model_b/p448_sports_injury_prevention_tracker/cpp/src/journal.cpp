#include "common.hpp"
using namespace std;
using namespace engine;

JournalLog::JournalLog(Repository& repository) : repository_(repository) {}

void JournalLog::record(const Snapshot& state, const string& label) {
    entries_.push_back({label, state});
}

i64 JournalLog::depth() const {
    return static_cast<i64>(entries_.size());
}

Status JournalLog::rollback(i64 steps, i64& reverted) {
    reverted = 0;
    if (entries_.empty()) {
        return Status::Empty;
    }
    i64 available = static_cast<i64>(entries_.size());
    i64 count = min(steps, available);
    size_t target = static_cast<size_t>(available - count);
    repository_.restore(entries_[target].second);
    entries_.erase(entries_.begin() + static_cast<long>(target), entries_.end());
    reverted = count;
    return Status::Ok;
}
