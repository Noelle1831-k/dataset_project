#include "common.hpp"

using namespace std;
using namespace engine;

JournalLog::JournalLog() {
    Snapshot empty;
    empty.rev = 0;
    snaps_.push_back(empty);
}

void JournalLog::record(const Snapshot &snap) {
    snaps_.push_back(snap);
}

i64 JournalLog::depth() const {
    return static_cast<i64>(snaps_.size()) - 1;
}

bool JournalLog::canRewind(i64 steps) const {
    if (steps < 1) {
        return false;
    }
    return steps <= depth();
}

Snapshot JournalLog::rewind(i64 steps) {
    size_t keep = snaps_.size() - static_cast<size_t>(steps);
    snaps_.resize(keep);
    return snaps_.back();
}

size_t JournalLog::entries() const {
    return snaps_.size();
}
