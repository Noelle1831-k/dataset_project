"use strict";

function createJournal() {
  const snapshots = [];

  function record(snapshot) {
    snapshots.push(snapshot);
  }

  function depth() {
    return snapshots.length;
  }

  function rollback(steps, registry) {
    const applied = Math.min(steps, snapshots.length);
    for (let index = 0; index < applied; index += 1) {
      const snapshot = snapshots.pop();
      registry.restore(snapshot);
    }
    return applied;
  }

  function clear() {
    snapshots.length = 0;
  }

  return { record, depth, rollback, clear };
}

module.exports = { createJournal };
