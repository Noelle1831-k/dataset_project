#include "common.hpp"

using namespace std;
using namespace engine;

namespace engine {

Journal::Journal(const Registry &registry) {
    snapshots_.push_back(registry.exportState());
}

void Journal::capture(const Registry &registry) {
    snapshots_.push_back(registry.exportState());
    while (snapshots_.size() > 128) {
        snapshots_.erase(snapshots_.begin());
    }
}

size_t Journal::history() const {
    return snapshots_.size() - 1;
}

bool Journal::rollback(Registry &registry, int steps, Status &status) {
    size_t available = history();
    if (available == 0) {
        status = Status::Empty;
        return false;
    }
    if (steps < 1 || static_cast<size_t>(steps) > available) {
        status = Status::BadRange;
        return false;
    }
    for (int count = 0; count < steps; ++count) {
        snapshots_.pop_back();
    }
    registry.loadState(snapshots_.back());
    return true;
}

} // namespace engine
