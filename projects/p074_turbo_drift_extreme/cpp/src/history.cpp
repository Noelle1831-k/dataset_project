#include "app.hpp"

Snapshot snapshot(const World &world) {
  Snapshot snap;
  snap.tick = world.tick;
  snap.cars = cloneCars(world.cars);
  return snap;
}

int record(World &world) {
  world.history.push_back(snapshot(world));
  int extra = static_cast<int>(world.history.size()) - MAX_HISTORY;
  while (extra > 0) {
    world.history.erase(world.history.begin());
    extra -= 1;
  }
  return static_cast<int>(world.history.size());
}

void restore(World &world, const Snapshot &snap) {
  world.tick = snap.tick;
  world.cars = cloneCars(snap.cars);
}

int depth(const World &world) {
  return static_cast<int>(world.history.size());
}

std::string undo(World &world, int k) {
  if (world.history.empty()) {
    return "UNDO_EMPTY";
  }
  if (k < 1 || k > static_cast<int>(world.history.size())) {
    return "BAD_ARGS";
  }
  int replay = 0;
  while (replay < k) {
    Snapshot snap = world.history.back();
    world.history.pop_back();
    restore(world, snap);
    replay += 1;
  }
  return "";
}

void clearHistory(World &world) {
  world.history.clear();
}
