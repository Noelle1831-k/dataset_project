#include "app.hpp"

using namespace std;

Snapshot capture(const World &world) {
    Snapshot snapshot;
    snapshot.roster = world.roster;
    snapshot.totalReward = world.totalReward;
    snapshot.totalDamage = world.totalDamage;
    snapshot.tracks = world.tracks;
    snapshot.hunted = world.hunted;
    snapshot.escaped = world.escaped;
    return snapshot;
}

void restore(World &world, const Snapshot &snapshot) {
    world.roster = snapshot.roster;
    world.totalReward = snapshot.totalReward;
    world.totalDamage = snapshot.totalDamage;
    world.tracks = snapshot.tracks;
    world.hunted = snapshot.hunted;
    world.escaped = snapshot.escaped;
}

void record(World &world) {
    world.history.push_back(capture(world));
    if (static_cast<int>(world.history.size()) > MAX_UNDO) {
        world.history.erase(world.history.begin());
    }
}

vector<string> rollback(World &world, int steps) {
    int popped = 0;
    while (popped < steps && !world.history.empty()) {
        Snapshot snapshot = world.history.back();
        world.history.pop_back();
        restore(world, snapshot);
        popped += 1;
    }
    if (popped > 0) {
        world.undos += popped;
    }
    return vector<string>(1, "OK UNDO " + to_string(popped));
}
