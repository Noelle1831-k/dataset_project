"use strict";

function createJournal() {
  const snapshots = [];

  function capture(registry) {
    snapshots.push(registry.snapshot());
  }

  function rollback(registry, steps) {
    const index = snapshots.length - steps;
    const saved = snapshots[index];
    registry.restore(saved);
    snapshots.length = index;
    return registry.size();
  }

  function count() {
    return snapshots.length;
  }

  function clear() {
    snapshots.length = 0;
  }

  return { capture, rollback, count, clear };
}

module.exports = { createJournal };
