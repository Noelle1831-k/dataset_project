#include "app.hpp"

void pushSnapshot(World &world) {
    Snapshot snap;
    snap.tick = world.tick;
    snap.escaped = world.escaped;
    snap.threat = world.threat;
    snap.rows = world.survivors;
    world.snaps.push_back(snap);
    if (world.snaps.size() > 32) {
        world.snaps.erase(world.snaps.begin());
    }
}

void discardSnapshot(World &world) {
    if (!world.snaps.empty()) {
        world.snaps.pop_back();
    }
}

std::string cmdUndo(World &world, const std::vector<std::string> &tokens) {
    if (tokens.size() != 1) {
        throw AppError{"ARG"};
    }
    if (world.snaps.empty()) {
        throw AppError{"NOUNDO"};
    }
    Snapshot snap = world.snaps.back();
    world.snaps.pop_back();
    world.tick = snap.tick;
    world.escaped = snap.escaped;
    world.threat = snap.threat;
    world.survivors = snap.rows;
    world.index.clear();
    for (std::size_t i = 0; i < world.survivors.size(); ++i) {
        world.index[world.survivors[i].sid] = static_cast<int>(i);
    }
    return "UNDO " + std::to_string(world.tick) + " " +
        std::to_string(world.snaps.size());
}
