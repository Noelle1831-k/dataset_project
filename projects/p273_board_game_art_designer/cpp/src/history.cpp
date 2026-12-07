#include "app.hpp"

using namespace std;

namespace artstudio {

bool History::empty() const {
    return snapshots.empty();
}

size_t History::remaining() const {
    return snapshots.size();
}

void History::push(const Snapshot &snapshot) {
    if (snapshots.size() >= static_cast<size_t>(MAX_HISTORY)) {
        snapshots.erase(snapshots.begin());
    }
    snapshots.push_back(snapshot);
}

bool History::pop(Snapshot &out) {
    if (snapshots.empty()) {
        return false;
    }
    out = snapshots.back();
    snapshots.pop_back();
    return true;
}

}  // namespace artstudio
