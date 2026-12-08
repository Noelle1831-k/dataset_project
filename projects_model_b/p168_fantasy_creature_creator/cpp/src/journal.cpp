#include "common.hpp"

using namespace std;
using namespace engine;

JournalLog::JournalLog(size_t max_depth) : max_depth_(max_depth) {}

void JournalLog::record(const Snapshot &state) {
    entries_.push_back(state);
    if (entries_.size() > max_depth_) {
        entries_.erase(entries_.begin());
    }
}

size_t JournalLog::depth() const {
    return entries_.size();
}

vector<Snapshot> JournalLog::undo(i64 steps, i64 *undone) {
    vector<Snapshot> taken;
    i64 remaining = steps;
    while (remaining > 0 && !entries_.empty()) {
        taken.push_back(entries_.back());
        entries_.pop_back();
        --remaining;
    }
    *undone = static_cast<i64>(taken.size());
    return taken;
}

void JournalLog::clear() {
    entries_.clear();
}
