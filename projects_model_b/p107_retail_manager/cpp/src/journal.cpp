#include "common.hpp"

using namespace std;
using namespace engine;

void JournalLog::reset(const StoreState &state, const ProductRegistry &registry) {
    snapshots_.clear();
    snapshots_.push_back(Snapshot{state.clone(), registry.clone()});
    cursor_ = 0;
}

void JournalLog::commit(const StoreState &state, const ProductRegistry &registry) {
    snapshots_.resize(static_cast<size_t>(cursor_ + 1));
    snapshots_.push_back(Snapshot{state.clone(), registry.clone()});
    cursor_ = static_cast<i64>(snapshots_.size()) - 1;
}

Snapshot JournalLog::rollback(i64 steps) {
    if (cursor_ <= 0) throw CliError("EMPTY", Status::Empty);
    if (steps > cursor_) throw CliError("RANGE", Status::BadArg);
    cursor_ -= steps;
    return Snapshot{snapshots_[static_cast<size_t>(cursor_)].state.clone(),
                    snapshots_[static_cast<size_t>(cursor_)].registry.clone()};
}
