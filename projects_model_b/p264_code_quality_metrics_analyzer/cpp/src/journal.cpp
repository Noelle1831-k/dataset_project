#include "common.hpp"

namespace engine {
void Journal::record(const std::vector<Project>& projects) {
    snapshots_.push_back(projects);
}

int Journal::undo(int steps, std::vector<Project>& restore) {
    if (steps <= 0 || snapshots_.empty()) return 0;
    int applied = std::min(steps, static_cast<int>(snapshots_.size()));
    for (int index = 0; index < applied; ++index) {
        restore = std::move(snapshots_.back());
        snapshots_.pop_back();
    }
    return applied;
}

int Journal::depth() const {
    return static_cast<int>(snapshots_.size());
}

bool Journal::hasSnapshots() const {
    return !snapshots_.empty();
}
} // namespace engine
