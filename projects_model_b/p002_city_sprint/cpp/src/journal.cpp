#include "common.hpp"

using namespace std;
using namespace engine;

void JournalLog::record(Repository &repository) {
    if (snapshots_.empty()) snapshots_.reserve(128);
    snapshots_.push_back(repository.snapshot());
}

bool JournalLog::undo(Repository &repository) {
    if (snapshots_.empty()) return false;
    vector<Racer> snapshot = snapshots_.back();
    snapshots_.pop_back();
    repository.restore(snapshot);
    return true;
}

int JournalLog::depth() const {
    return static_cast<int>(snapshots_.size());
}

void JournalLog::clear() {
    snapshots_.clear();
}
