#include "common.hpp"
using namespace std;
using namespace engine;

void Journal::record(const Registry &registry) {
    if (snapshots.capacity() == 0) {
        snapshots.reserve(64);
    }
    snapshots.push_back(registry.snapshot());
}

int Journal::depth() const {
    return static_cast<int>(snapshots.size());
}

bool Journal::canRollback(int count) const {
    return count >= 1 && count <= depth();
}

int Journal::rollback(Registry &registry, int count) {
    size_t keep = snapshots.size() - static_cast<size_t>(count);
    vector<Piece> chosen = snapshots[keep];
    snapshots.erase(snapshots.begin() + static_cast<long>(keep), snapshots.end());
    registry.restore(chosen);
    return depth();
}
