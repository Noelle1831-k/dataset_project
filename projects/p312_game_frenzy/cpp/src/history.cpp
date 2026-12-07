#include "app.hpp"

static Snapshot capture(const World &world) {
    Snapshot snapshot;
    for (std::size_t index = 0; index < world.fighters.size(); index += 1) {
        snapshot.fighters.push_back(world.fighters[index].clone());
    }
    snapshot.points = world.points;
    snapshot.unlocked = world.unlocked;
    return snapshot;
}

static void restore(World &world, const Snapshot &snapshot) {
    world.fighters = snapshot.fighters;
    world.points = snapshot.points;
    world.unlocked = snapshot.unlocked;
}

void pushSnapshot(World &world) {
    if (world.snapshots.size() >= 48) {
        world.snapshots.erase(world.snapshots.begin());
    }
    world.snapshots.push_back(capture(world));
}

long long undoSteps(World &world, long long steps) {
    long long applied = 0;
    while (applied < steps && !world.snapshots.empty()) {
        Snapshot snapshot = world.snapshots.back();
        world.snapshots.pop_back();
        restore(world, snapshot);
        applied += 1;
    }
    return applied;
}

std::string runUndo(World &world, long long steps) {
    long long applied = undoSteps(world, steps);
    return "OK UNDO " + std::to_string(applied);
}
