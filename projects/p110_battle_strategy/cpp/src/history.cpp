#include "app.hpp"

using namespace std;

Snapshot snapshot(const World &world) {
  Snapshot snap;
  snap.ready = world.ready;
  snap.sectors = world.sectors;
  snap.supplyTotal = world.supplyTotal;
  snap.supplyLeft = world.supplyLeft;
  snap.units = world.units;
  return snap;
}

void restore(World &world, const Snapshot &snap) {
  world.ready = snap.ready;
  world.sectors = snap.sectors;
  world.supplyTotal = snap.supplyTotal;
  world.supplyLeft = snap.supplyLeft;
  world.units = snap.units;
}

void pushSnapshot(vector<Snapshot> &log, const World &world) {
  log.push_back(snapshot(world));
  while ((int)log.size() > MAX_HISTORY) {
    log.erase(log.begin());
  }
}

int undo(World &world, vector<Snapshot> &log) {
  if (log.empty()) {
    return -1;
  }
  Snapshot snap = log.back();
  log.pop_back();
  restore(world, snap);
  return (int)log.size();
}
