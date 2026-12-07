"use strict";

function createJournal() {
  const snapshots = [];

  function record(registry) {
    snapshots.push(registry.snapshot());
  }

  function depth() {
    return snapshots.length;
  }

  function canRollback(count) {
    return count >= 1 && count <= snapshots.length;
  }

  function rollback(registry, count) {
    const chosen = snapshots.slice(-count);
    snapshots.length -= count;
    registry.restore(chosen[0]);
    return snapshots.length;
  }

  return { record, depth, canRollback, rollback };
}

module.exports = { createJournal };
