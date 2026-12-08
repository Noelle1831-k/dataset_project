#include "common.hpp"

using namespace std;
using namespace engine;

namespace engine {

void JournalLog::record(const Snapshot &snapshot) {
    snapshots_.push_back(snapshot);
}

size_t JournalLog::size() const {
    return snapshots_.size();
}

bool JournalLog::empty() const {
    return snapshots_.empty();
}

bool JournalLog::rewind(i64 steps, Snapshot &out) {
    if (steps < 1 || static_cast<size_t>(steps) > snapshots_.size()) return false;
    const size_t index = snapshots_.size() - static_cast<size_t>(steps);
    out = snapshots_[index];
    snapshots_.resize(index);
    return true;
}

size_t JournalLog::depth() const {
    return snapshots_.size();
}

}  // namespace engine
