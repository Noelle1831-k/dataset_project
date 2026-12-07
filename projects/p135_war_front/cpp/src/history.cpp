#include "app.hpp"

Snapshot capture(const World &world) {
    Snapshot snap;
    snap.gold = world.gold;
    snap.supply = world.supply;
    snap.turn = world.turn;
    snap.reserve = world.reserve;
    snap.sectors = world.sectors;
    return snap;
}

void apply(World &world, const Snapshot &snap) {
    world.gold = snap.gold;
    world.supply = snap.supply;
    world.turn = snap.turn;
    world.reserve = snap.reserve;
    world.sectors = snap.sectors;
}

int record(World &world) {
    if (!world.initialized) {
        return 0;
    }
    world.history.push_back(capture(world));
    while (static_cast<int>(world.history.size()) > MAX_HISTORY) {
        world.history.erase(world.history.begin());
    }
    return static_cast<int>(world.history.size());
}

bool undo(World &world, int &depth, int &turn) {
    if (world.history.empty()) {
        return false;
    }
    Snapshot snap = world.history.back();
    world.history.pop_back();
    apply(world, snap);
    depth = static_cast<int>(world.history.size());
    turn = world.turn;
    return true;
}
