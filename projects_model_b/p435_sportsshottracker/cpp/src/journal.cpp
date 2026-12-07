#include "common.hpp"

namespace engine {
using namespace std;

JournalLog::JournalLog(size_t limit) : limit_(limit) {}

void JournalLog::record(const string &label, const Registry::Snapshot &state) {
    Entry entry;
    entry.label = label;
    entry.state = state;
    entries_.push_back(entry);
    if (entries_.size() > limit_) {
        entries_.pop_front();
    }
}

size_t JournalLog::depth() const {
    return entries_.size();
}

Status JournalLog::rollback(i64 steps, Registry &registry, RollbackResult &out) {
    if (entries_.empty()) {
        return Status::RollbackEmpty;
    }
    if (steps < 1 || steps > static_cast<i64>(entries_.size())) {
        return Status::RollbackRange;
    }
    const size_t offset = entries_.size() - static_cast<size_t>(steps);
    const Registry::Snapshot state = entries_[offset].state;
    entries_.erase(entries_.begin() + static_cast<long>(offset), entries_.end());
    registry.load(state);
    out.steps = steps;
    out.shots = registry.count_shots();
    out.athletes = registry.count_athletes();
    return Status::Ok;
}

vector<string> JournalLog::labels() const {
    vector<string> found;
    for (size_t idx = 0; idx < entries_.size(); ++idx) {
        found.push_back(entries_[idx].label);
    }
    return found;
}

}  // namespace engine
