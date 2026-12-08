"use strict";
function createJournal() {
  let snapshots = [];

  return {
    reset(snapshot) {
      snapshots = [snapshot];
    },
    record(snapshot) {
      snapshots.push(snapshot);
    },
    version() {
      return snapshots.length - 1;
    },
    rollback(steps) {
      if (steps < 0 || steps > this.version()) return null;
      const target = snapshots.length - 1 - steps;
      const snapshot = snapshots[target];
      snapshots = snapshots.slice(0, target + 1);
      return snapshot;
    },
    historySize() {
      return snapshots.length;
    },
  };
}

module.exports = { createJournal };
