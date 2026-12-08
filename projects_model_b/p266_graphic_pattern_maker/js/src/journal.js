"use strict";

function validSteps(snapshots, steps) {
  return steps >= 1 && steps <= snapshots.length;
}

function restoreOne(registry, snapshots) {
  const snapshot = snapshots.pop();
  registry.restore(snapshot);
}

function createJournal() {
  const snapshots = [];
  return {
    capture: (registry) => { snapshots.push(registry.snapshot()); },
    remaining: () => snapshots.length,
    historyDepth: () => snapshots.length,
    rollback: (registry, steps) => {
      if (!validSteps(snapshots, steps)) return false;
      for (let index = 0; index < steps; index += 1) {
        restoreOne(registry, snapshots);
      }
      return true;
    },
  };
}

module.exports = { createJournal };
