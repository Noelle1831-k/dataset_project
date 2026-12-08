"use strict";

function createRegistry() {
  const entries = new Map();
  let revision = 0;
  return {
    register(racer) {
      if (entries.has(racer.id)) return false;
      entries.set(racer.id, racer);
      return true;
    },
    get(id) {
      return entries.get(id) || null;
    },
    remove(id) {
      return entries.delete(id);
    },
    allRacers() {
      return Array.from(entries.values());
    },
    count() {
      return entries.size;
    },
    totalRuns() {
      return Array.from(entries.values()).reduce((total, racer) => total + racer.runs, 0);
    },
    totalPoints() {
      return Array.from(entries.values()).reduce((total, racer) => total + racer.points, 0);
    },
    revision() {
      return revision;
    },
    bumpRevision() {
      revision += 1;
      return revision;
    },
    snapshot() {
      return {
        rev: revision,
        racers: Array.from(entries.values(), (racer) => ({
          id: racer.id, car: racer.car, speed: racer.speed, grip: racer.grip,
          runs: racer.runs, points: racer.points, best: racer.best,
        })),
      };
    },
    restore(state) {
      entries.clear();
      for (const item of state.racers) entries.set(item.id, { ...item });
      revision = state.rev;
    },
  };
}

module.exports = { createRegistry };
