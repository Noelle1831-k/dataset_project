"use strict";

function createJournal() {
  const snapshots = [[]];

  return {
    record(tasks) {
      snapshots.push(tasks.map((task) => ({ ...task })));
      return snapshots.length - 1;
    },
    rollback(steps) {
      if (steps < 1 || steps >= snapshots.length) {
        throw new Error("EMPTY");
      }
      const target = snapshots.length - 1 - steps;
      const restored = snapshots[target].map((task) => ({ ...task }));
      snapshots.splice(target + 1);
      return restored;
    },
    depth() {
      return snapshots.length - 1;
    }
  };
}

module.exports = { createJournal };
