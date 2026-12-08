#include "common.hpp"

using namespace std;

namespace engine {

void JournalLog::capture(const Registry &repository) {
    snapshots_.push_back(repository.snapshot());
    if (snapshots_.size() > 4096) snapshots_.erase(snapshots_.begin());
}

size_t JournalLog::depth() const {
    return snapshots_.size();
}

int JournalLog::rollback(i64 steps, Registry &repository) {
    if (steps <= 0 || static_cast<size_t>(steps) > snapshots_.size()) return -1;
    size_t count = static_cast<size_t>(steps);
    size_t start = snapshots_.size() - count;
    vector<Track> target = snapshots_[start];
    snapshots_.erase(snapshots_.begin() + static_cast<long>(start),
                     snapshots_.end());
    repository.restore(target);
    return static_cast<int>(snapshots_.size());
}

}
