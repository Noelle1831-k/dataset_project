#include "common.hpp"
using namespace std;
using namespace engine;

void JournalLog::record(const Registry& registry, const string& action) {
    snapshots_.push_back(registry.snapshot());
    actions_.push_back(action);
}

size_t JournalLog::depth() const {
    return snapshots_.size();
}

string JournalLog::last_action() const {
    return actions_.empty() ? "NONE" : actions_.back();
}

pair<i64, i64> JournalLog::rollback(Registry& registry, i64 steps) {
    if (steps < 1) throw ProtocolError(Status::BadArg);
    if (snapshots_.empty()) throw ProtocolError(Status::Empty);
    if (static_cast<size_t>(steps) > snapshots_.size()) throw ProtocolError(Status::BadArg);
    size_t target = snapshots_.size() - static_cast<size_t>(steps);
    snapshots_.erase(snapshots_.begin() + static_cast<long>(target), snapshots_.end());
    actions_.erase(actions_.begin() + static_cast<long>(target), actions_.end());
    if (target == 0) registry.restore(map<string, Series>());
    else registry.restore(snapshots_[target - 1]);
    return {steps, static_cast<i64>(snapshots_.size())};
}
