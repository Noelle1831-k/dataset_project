"use strict";

function createJournal(capacity = 900) {
  const snapshots = [];

  return {
    record(registry) {
      if (snapshots.length >= capacity) {
        return false;
      }
      snapshots.push(registry.snapshot());
      return true;
    },
    depth() {
      return snapshots.length;
    },
    rollback(registry, steps) {
      if (steps === 0) {
        return true;
      }
      if (steps < 0 || steps > snapshots.length) {
        return false;
      }
      const restoreAt = snapshots.length - steps;
      registry.restore(snapshots[restoreAt]);
      snapshots.splice(restoreAt);
      return true;
    },
  };
}

module.exports = { createJournal };
