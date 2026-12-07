#include "common.hpp"

using namespace std;
using namespace engine;

void Journal::clear()
{
    history_.clear();
}

void Journal::record(const Race &race, Registry &registry)
{
    Snapshot snapshot;
    snapshot.race = race;
    snapshot.cars = registry.snapshot();
    history_.push_back(snapshot);
}

size_t Journal::size() const
{
    return history_.size();
}

bool Journal::undo(i64 steps, Race &race, Registry &registry)
{
    if (steps < 1 || steps > static_cast<i64>(history_.size())) {
        return false;
    }
    size_t start = history_.size() - static_cast<size_t>(steps);
    Snapshot snapshot = history_[start];
    history_.erase(history_.begin() + static_cast<long>(start), history_.end());
    registry.restore(snapshot.cars);
    race = snapshot.race;
    return true;
}
