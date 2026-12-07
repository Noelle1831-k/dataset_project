#include "common.hpp"

using namespace std;
using namespace engine;

void Journal::record(const Hunter &hunter, const string &kind, i64 delta) {
    JournalEntry entry;
    entry.hunterId = hunter.id;
    entry.kind = kind;
    entry.delta = delta;
    entry.snapshot = hunter;
    entries_.push_back(entry);
}

int Journal::countFor(const string &hunterId) const {
    int count = 0;
    for (const JournalEntry &entry : entries_) {
        if (entry.hunterId == hunterId) {
            ++count;
        }
    }
    return count;
}

RollbackInfo Journal::rollback(Hunter &hunter, int steps) {
    vector<size_t> matches;
    for (size_t index = 0; index < entries_.size(); ++index) {
        if (entries_[index].hunterId == hunter.id) {
            matches.push_back(index);
        }
    }
    if (matches.empty()) {
        throw ProtocolError{Status::NoHistory};
    }
    const int actual = min(steps, static_cast<int>(matches.size()));
    const size_t target = matches[matches.size() - static_cast<size_t>(actual)];
    const string hunterId = hunter.id;
    hunter = entries_[target].snapshot;
    vector<JournalEntry> kept;
    kept.reserve(entries_.size());
    int removed = 0;
    for (size_t index = 0; index < entries_.size(); ++index) {
        if (index >= target && entries_[index].hunterId == hunterId) {
            ++removed;
        } else {
            kept.push_back(entries_[index]);
        }
    }
    entries_.swap(kept);
    RollbackInfo info;
    info.actual = actual;
    info.removed = removed;
    return info;
}

vector<i64> Journal::scoreGains(const string &hunterId) const {
    vector<i64> gains;
    for (const JournalEntry &entry : entries_) {
        if (entry.kind != "HUNT") {
            continue;
        }
        if (!hunterId.empty() && entry.hunterId != hunterId) {
            continue;
        }
        gains.push_back(entry.delta);
    }
    return gains;
}
