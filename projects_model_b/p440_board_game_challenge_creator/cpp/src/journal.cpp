#include "common.hpp"

using namespace std;

namespace engine {

void Journal::record(const Snapshot &snapshot) {
    snaps.push_back(snapshot);
    if (static_cast<int>(snaps.size()) > kMaxDepth) {
        snaps.erase(snaps.begin());
    }
}

int Journal::depth() const {
    return static_cast<int>(snaps.size());
}

void Journal::clear() {
    snaps.clear();
}

Status Journal::undo(int steps, Snapshot &out) {
    if (snaps.empty()) {
        return Status::Empty;
    }
    if (steps < 1 || steps > kMaxDepth) {
        return Status::Range;
    }
    if (steps > static_cast<int>(snaps.size())) {
        return Status::Range;
    }
    for (int i = 0; i < steps; ++i) {
        out = snaps.back();
        snaps.pop_back();
    }
    return Status::Ok;
}

}  // namespace engine
