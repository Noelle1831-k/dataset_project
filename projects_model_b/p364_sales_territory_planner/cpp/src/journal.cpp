#include "common.hpp"
using namespace std;
using namespace engine;

static const size_t HISTORY_CAP = 200;

void Journal::record(const Registry &registry, const string &action,
                     const string &target) {
    Entry entry;
    entry.snapshot = registry.snapshot();
    entry.action = action;
    entry.target = target;
    entries_.push_back(std::move(entry));
    while (entries_.size() > HISTORY_CAP) entries_.pop_front();
}

bool Journal::undo(Registry &registry, i64 steps) {
    if (entries_.empty() || steps <= 0
        || static_cast<size_t>(steps) > entries_.size()) {
        return false;
    }
    size_t count = static_cast<size_t>(steps);
    size_t index = entries_.size() - count;
    registry.restore(entries_[index].snapshot);
    while (count > 0) {
        entries_.pop_back();
        --count;
    }
    return true;
}

size_t Journal::depth() const {
    return entries_.size();
}
