#include "app.hpp"

History::History(long long limit) : limit_(limit) {}

void History::record(const Store &store, const std::string &action) {
    if (limit_ <= 0) {
        return;
    }
    while (static_cast<long long>(snapshots_.size()) >= limit_) {
        snapshots_.erase(snapshots_.begin());
    }
    Snapshot snapshot;
    snapshot.state = store;
    snapshot.action = action;
    snapshots_.push_back(snapshot);
}

void History::discard() {
    if (!snapshots_.empty()) {
        snapshots_.pop_back();
    }
}

std::string History::undo(Store &store) {
    if (snapshots_.empty()) {
        return "";
    }
    Snapshot snapshot = snapshots_.back();
    snapshots_.pop_back();
    store = snapshot.state;
    return snapshot.action;
}

long long History::depth() const {
    return static_cast<long long>(snapshots_.size());
}
