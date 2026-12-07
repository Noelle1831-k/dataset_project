// Snapshot journal for deterministic rollback replay.
"use strict";

function createJournal(capacity = 4096) {
  const snapshots = [];

  function record(registry) {
    snapshots.push(registry.snapshot());
    if (snapshots.length > capacity) {
      snapshots.shift();
    }
  }

  function depth() {
    return snapshots.length;
  }

  function rollback(registry, steps) {
    const actual = Math.min(steps, snapshots.length);
    for (let index = 0; index < actual; index += 1) {
      registry.restore(snapshots.pop());
    }
    return actual;
  }

  return { record, depth, rollback };
}

module.exports = { createJournal };
