"use strict";

function createJournal() {
  const snapshots = [];

  function record(registry) {
    snapshots.push(registry.snapshot());
  }

  function depth() {
    return snapshots.length;
  }

  function rollback(registry, steps) {
    if (steps < 1 || steps > snapshots.length) {
      return false;
    }
    let snapshot = null;
    for (let index = 0; index < steps; index += 1) {
      snapshot = snapshots.pop();
    }
    registry.restore(snapshot);
    return true;
  }

  function clear() {
    snapshots.length = 0;
  }

  return { record, depth, rollback, clear };
}

module.exports = { createJournal };
