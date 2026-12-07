#include "common.hpp"
using namespace std;
using namespace engine;

void Journal::capture(const vector<Task> &snapshot) {
    entries_.push_back(snapshot);
    if (entries_.size() > 256) {
        entries_.pop_front();
    }
}

bool Journal::rollback(i64 steps, Registry &registry, i64 &restored) {
    if (steps < 1 || steps > static_cast<i64>(entries_.size())) {
        return false;
    }
    size_t index = entries_.size() - static_cast<size_t>(steps);
    vector<Task> snapshot = entries_[index];
    entries_.erase(entries_.begin() + static_cast<long>(index), entries_.end());
    registry.restore(snapshot);
    restored = static_cast<i64>(snapshot.size());
    return true;
}
