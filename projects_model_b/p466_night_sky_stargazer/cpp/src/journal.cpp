#include "common.hpp"
using namespace std;
using namespace engine;

namespace {
constexpr size_t HISTORY_LIMIT = 128;
}

void Journal::push(const Snapshot &snapshot) {
    if (states_.size() >= HISTORY_LIMIT) states_.pop_front();
    states_.push_back(snapshot);
}

Status Journal::rollback(int steps, Snapshot &snapshot) {
    if (steps < 0 || static_cast<size_t>(steps) > states_.size()) {
        return Status::RollbackRange;
    }
    if (steps == 0) return Status::Ok;
    const size_t index = states_.size() - static_cast<size_t>(steps);
    snapshot = states_[index];
    states_.resize(index);
    return Status::Ok;
}

size_t Journal::depth() const {
    return states_.size();
}
