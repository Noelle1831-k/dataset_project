"use strict";

function createJournal() {
  const snapshots = [];

  function depth() {
    return snapshots.length;
  }

  function remember(entries, budget) {
    snapshots.push({ entries, budget: Number(budget) });
  }

  function rollback(steps) {
    if (steps < 1 || steps > snapshots.length) {
      return undefined;
    }
    const index = snapshots.length - steps;
    const saved = snapshots[index];
    snapshots.splice(index, snapshots.length - index);
    return saved;
  }

  function clear() {
    snapshots.length = 0;
  }

  return { depth, remember, rollback, clear };
}

module.exports = { createJournal };
