#include "common.hpp"

using namespace std;
using namespace engine;

void Journal::record(const Snapshot &before, const string &action) {
    entries_.push_back({before, action});
}

bool Journal::has_history() const {
    return !entries_.empty();
}

size_t Journal::size() const {
    return entries_.size();
}

void Journal::discard_tail(size_t keep) {
    while (entries_.size() > keep) entries_.pop_back();
}

optional<Snapshot> Journal::rewind(i64 steps) {
    if (steps < 1 || static_cast<size_t>(steps) > entries_.size()) return nullopt;
    size_t count = static_cast<size_t>(steps);
    Snapshot target = entries_[entries_.size() - count].before;
    discard_tail(entries_.size() - count);
    return target;
}
