#include "app.hpp"

namespace sg {

int History::depth() const {
    return static_cast<int>(snapshots.size());
}

bool History::has_undo() const {
    return !snapshots.empty();
}

void History::push(const State& saved) {
    if (snapshots.size() >= static_cast<std::size_t>(HISTORY_LIMIT)) {
        snapshots.erase(snapshots.begin());
    }
    snapshots.push_back(saved);
}

int History::undo(State& state) {
    if (snapshots.empty()) {
        return -1;
    }
    state = snapshots.back();
    snapshots.pop_back();
    return static_cast<int>(snapshots.size());
}

}
