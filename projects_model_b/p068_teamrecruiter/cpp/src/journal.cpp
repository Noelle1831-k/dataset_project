#include "common.hpp"
using namespace std;
using namespace engine;

JournalState JournalLog::copy_state(const JournalState& state) const {
    return {state.budget, state.players};
}

size_t JournalLog::size() const {
    return snapshots_.size();
}

void JournalLog::reset(const JournalState& state) {
    snapshots_.clear();
    snapshots_.push_back(copy_state(state));
}

size_t JournalLog::record(const JournalState& state) {
    snapshots_.push_back(copy_state(state));
    return snapshots_.size() - 1;
}

size_t JournalLog::depth() const {
    return snapshots_.empty() ? 0 : snapshots_.size() - 1;
}

optional<JournalState> JournalLog::rollback(size_t steps) {
    if (steps < 1 || steps > depth()) return nullopt;
    size_t target = snapshots_.size() - 1 - steps;
    JournalState restored = copy_state(snapshots_[target]);
    snapshots_.resize(target + 1);
    return restored;
}
