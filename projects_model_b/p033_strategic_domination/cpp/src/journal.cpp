#include "common.hpp"
using namespace std;
namespace engine {
namespace {
Snapshot captureState(const vector<Territory> &items, i64 round) {
    Snapshot snapshot;
    snapshot.round = round;
    snapshot.items = items;
    return snapshot;
}
} // namespace
void JournalLog::push(const vector<Territory> &items, i64 round) {
    if (snapshots_.size() >= static_cast<size_t>(kMaxHistory)) snapshots_.pop_front();
    snapshots_.push_back(captureState(items, round));
}
optional<Snapshot> JournalLog::rollback(int steps) {
    if (steps < 1 || static_cast<size_t>(steps) >= snapshots_.size()) return nullopt;
    const size_t index = snapshots_.size() - 1 - static_cast<size_t>(steps);
    Snapshot restored = snapshots_[index];
    snapshots_.resize(index + 1);
    return restored;
}
} // namespace engine
