#include "common.hpp"

#include <utility>

namespace engine {

void JournalLog::record(const Registry& registry) {
    RegistrySnapshot snapshot;
    snapshot.tasks = registry.tasks;
    snapshot.habits = registry.habits;
    snapshot.slots = registry.slots;
    entries_.push_back(std::move(snapshot));
}

std::size_t JournalLog::depth() const {
    return entries_.size();
}

bool JournalLog::undo(Registry& registry, int steps) {
    if (steps < 1 || static_cast<std::size_t>(steps) > entries_.size()) {
        return false;
    }
    for (int i = 0; i < steps; ++i) {
        RegistrySnapshot snapshot = std::move(entries_.back());
        entries_.pop_back();
        registry.tasks = std::move(snapshot.tasks);
        registry.habits = std::move(snapshot.habits);
        registry.slots = std::move(snapshot.slots);
    }
    return true;
}

}  // namespace engine
