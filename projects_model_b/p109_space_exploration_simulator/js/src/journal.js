"use strict";

function createJournal(registry) {
  const snapshots = [registry.snapshot()];

  function record(current) {
    snapshots.push(current.snapshot());
  }

  function depth() {
    return snapshots.length;
  }

  function rollback(steps, current) {
    if (steps < 1 || steps >= snapshots.length) return null;
    const target = snapshots.length - 1 - steps;
    current.restore(snapshots[target]);
    snapshots.length = target + 1;
    return current.count();
  }

  function historyIds() {
    return snapshots.map((snapshot) => snapshot.size);
  }

  return { record, depth, rollback, historyIds };
}

module.exports = { createJournal };
