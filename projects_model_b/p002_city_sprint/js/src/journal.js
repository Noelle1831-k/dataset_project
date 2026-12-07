"use strict";

function createJournal() {
  const snapshots = [];
  return {
    record(registry) {
      snapshots.push(registry.snapshot());
    },
    depth() {
      return snapshots.length;
    },
    undo(registry) {
      if (snapshots.length === 0) return null;
      const snapshot = snapshots.pop();
      registry.restore(snapshot);
      return "snapshot";
    },
    clear() {
      snapshots.length = 0;
    },
  };
}

module.exports = { createJournal };
