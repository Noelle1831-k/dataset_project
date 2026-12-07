#include "common.hpp"

using namespace std;
using namespace engine;

namespace {
constexpr size_t MAX_HISTORY = 1024;
} // namespace

void Journal::record(const RegistryState &state) {
    if (entries_.size() >= MAX_HISTORY) {
        entries_.erase(entries_.begin());
    }
    entries_.push_back(state);
}

int Journal::count() const {
    return static_cast<int>(entries_.size());
}

bool Journal::canRollback(int steps) const {
    return steps >= 1 && static_cast<size_t>(steps) <= entries_.size();
}

RegistryState Journal::rollback(Registry &registry, int steps) {
    size_t index = entries_.size() - static_cast<size_t>(steps);
    RegistryState state = entries_[index];
    entries_.erase(entries_.begin() + static_cast<long>(index), entries_.end());
    registry.restore(state);
    return state;
}
