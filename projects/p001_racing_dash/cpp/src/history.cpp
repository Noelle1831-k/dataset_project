#include "app.hpp"

Snapshot snapshot(const World &world) {
    Snapshot snap;
    snap.active = world.has_race;
    if (!world.has_race) {
        snap.length = 0;
        snap.tick = 0;
        return snap;
    }
    snap.length = world.race.length;
    snap.tick = world.race.tick;
    snap.order = world.race.order;
    for (std::size_t i = 0; i < world.race.order.size(); i += 1) {
        std::map<std::string, Car>::const_iterator it =
            world.race.cars.find(world.race.order[i]);
        if (it != world.race.cars.end()) {
            snap.cars.push_back(it->second);
        }
    }
    return snap;
}

void restore(World &world, const Snapshot &snap) {
    world.has_race = snap.active;
    world.race = Race();
    if (!snap.active) {
        return;
    }
    world.race.length = snap.length;
    world.race.tick = snap.tick;
    world.race.order = snap.order;
    for (std::size_t i = 0; i < snap.cars.size(); i += 1) {
        const Car &car = snap.cars[i];
        world.race.cars[car.id] = car;
    }
}

void pushUndo(World &world, const std::string &label) {
    UndoEntry entry;
    entry.label = label;
    entry.state = snapshot(world);
    world.undo.push_back(entry);
    while (world.undo.size() > MAX_DEPTH) {
        world.undo.erase(world.undo.begin());
    }
}

std::string undo(World &world) {
    if (world.undo.empty()) {
        throw DashError("ERR NO_UNDO");
    }
    UndoEntry entry = world.undo.back();
    world.undo.pop_back();
    restore(world, entry.state);
    return entry.label;
}
