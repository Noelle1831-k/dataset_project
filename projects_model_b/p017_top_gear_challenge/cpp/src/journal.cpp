#include "common.hpp"

using namespace std;

namespace engine {

void Journal::clear() {
    entries_.clear();
}

void Journal::push(const Snapshot &snap) {
    if (entries_.size() >= kSnapshotLimit) {
        entries_.pop_front();
    }
    entries_.push_back(snap);
}

size_t Journal::size() const {
    return entries_.size();
}

bool Journal::takeBack(i64 count, vector<Snapshot> &out) {
    if (count < 0 || static_cast<size_t>(count) > entries_.size()) {
        return false;
    }
    for (i64 i = 0; i < count; i += 1) {
        out.push_back(entries_.back());
        entries_.pop_back();
    }
    return true;
}

}  // namespace engine
