#include "common.hpp"

namespace engine {
using namespace std;

JournalLog::JournalLog(Registry &registry, size_t limit)
    : registry_(registry), limit_(limit) {
    snapshots_.push_back(registry_.clone_users());
}

size_t JournalLog::depth() const {
    return snapshots_.size() - 1;
}

void JournalLog::capture() {
    snapshots_.push_back(registry_.clone_users());
    if (snapshots_.size() > limit_ + 1) {
        snapshots_.pop_front();
    }
}

bool JournalLog::rollback(int steps) {
    if (steps < 1 || static_cast<size_t>(steps) > depth()) {
        return false;
    }
    size_t target = snapshots_.size() - 1 - static_cast<size_t>(steps);
    registry_.replace_users(snapshots_[target]);
    snapshots_.resize(target + 1);
    return true;
}

void JournalLog::reset() {
    snapshots_.clear();
    snapshots_.push_back(registry_.clone_users());
}

}  // namespace engine
