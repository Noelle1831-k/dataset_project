#include "common.hpp"
using namespace std;
using namespace engine;

void Journal::record(const Registry &snapshot) {
    if (snapshots_.size() >= 64) {
        snapshots_.pop_front();
    }
    snapshots_.push_back(snapshot);
}

bool Journal::rollback(i64 count, Registry &target) {
    if (count < 1 || static_cast<size_t>(count) > snapshots_.size()) {
        return false;
    }
    size_t target_index = snapshots_.size() - static_cast<size_t>(count);
    target = snapshots_[target_index];
    while (snapshots_.size() > target_index) {
        snapshots_.pop_back();
    }
    return true;
}

size_t Journal::depth() const {
    return snapshots_.size();
}
