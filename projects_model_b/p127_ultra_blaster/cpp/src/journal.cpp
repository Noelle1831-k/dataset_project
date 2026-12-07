#include "common.hpp"

using namespace std;

namespace engine {

void Journal::clear() {
    snapshots_.clear();
}

i64 Journal::depth() const {
    return static_cast<i64>(snapshots_.size());
}

void Journal::record(const World &world, const vector<Enemy> &enemies) {
    Snapshot snapshot;
    snapshot.world = world;
    snapshot.enemies = cloneEnemies(enemies);
    snapshots_.push_back(snapshot);
}

bool Journal::rollback(i64 count, World &world, vector<Enemy> &enemies) {
    if (count < 1 || count > depth()) {
        return false;
    }
    i64 keep = depth() - count;
    world = snapshots_[static_cast<size_t>(keep)].world;
    enemies = cloneEnemies(snapshots_[static_cast<size_t>(keep)].enemies);
    snapshots_.resize(static_cast<size_t>(keep));
    return true;
}

}  // namespace engine
