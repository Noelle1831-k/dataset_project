#include "common.hpp"

using namespace std;
using namespace engine;

void JournalLog::reset(const State &state) {
    snapshots_.clear();
    entries_.clear();
    snapshots_.push_back(cloneState(state));
    seq_ = 0;
}

void JournalLog::record(const State &state, const string &command,
                        const string &note) {
    seq_ += 1;
    JournalEntry entry;
    entry.seq = seq_;
    entry.tick = state.tick;
    entry.command = command;
    entry.note = note;
    entries_.push_back(entry);
    snapshots_.push_back(cloneState(state));
    if (snapshots_.size() > 80) {
        snapshots_.erase(snapshots_.begin());
        entries_.erase(entries_.begin());
    }
}

int JournalLog::depth() const {
    return snapshots_.empty() ? 0 : static_cast<int>(snapshots_.size()) - 1;
}

int JournalLog::size() const {
    return static_cast<int>(entries_.size());
}

RollbackResult JournalLog::rollback(int steps) {
    RollbackResult out;
    if (steps < 1 || steps > depth()) {
        out.error = "ROLLBACK_RANGE";
        return out;
    }
    const int keep = static_cast<int>(snapshots_.size()) - 1 - steps;
    out.state = cloneState(snapshots_[static_cast<size_t>(keep)]);
    out.tick = out.state.tick;
    out.ok = true;
    snapshots_.resize(static_cast<size_t>(keep + 1));
    entries_.resize(static_cast<size_t>(keep));
    seq_ = static_cast<int>(entries_.size());
    return out;
}

vector<JournalEntry> JournalLog::historyRows(int limit) const {
    size_t start = 0;
    if (limit > 0 && static_cast<size_t>(limit) < entries_.size()) {
        start = entries_.size() - static_cast<size_t>(limit);
    }
    vector<JournalEntry> rows;
    for (size_t i = start; i < entries_.size(); i += 1) {
        rows.push_back(entries_[i]);
    }
    return rows;
}
