#include "common.hpp"

using namespace std;

namespace engine {

void Journal::reset(const Engine &engine) {
    snapshots_.clear();
    snapshots_.push_back(engine.snapshot());
}

void Journal::record(const Engine &engine) {
    snapshots_.push_back(engine.snapshot());
}

bool Journal::has_baseline() const {
    return !snapshots_.empty();
}

Status Journal::rollback(Engine &engine, i64 steps) {
    if (steps < 1 || steps >= static_cast<i64>(snapshots_.size())) {
        return Status::Range;
    }
    size_t target = snapshots_.size() - static_cast<size_t>(steps) - 1;
    engine.restore(snapshots_[target]);
    snapshots_.resize(target + 1);
    return Status::Ok;
}

}  // namespace engine
