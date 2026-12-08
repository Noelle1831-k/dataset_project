#include "common.hpp"
using namespace std;
using namespace engine;

void Journal::clear()
{
    entries_.clear();
}

void Journal::record(const Expedition &state)
{
    entries_.push_back(state);
}

size_t Journal::size() const
{
    return entries_.size();
}

int Journal::restore(int steps, Expedition &target)
{
    if (entries_.empty()) {
        return 1;
    }
    if (steps > static_cast<int>(entries_.size())) {
        return 2;
    }
    for (int i = 0; i < steps; ++i) {
        target = entries_.back();
        entries_.pop_back();
    }
    return 0;
}
