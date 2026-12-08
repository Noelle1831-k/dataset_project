"use strict";

function clone(value) {
  // Snapshots contain only plain protocol data, so JSON copying is exact.
  return JSON.parse(JSON.stringify(value));
}

function createJournal() {
  // LIFO store for complete pre-operation snapshots.
  const snapshots = [];
  let rollbacks = 0;

  function clear() {
    snapshots.length = 0;
    rollbacks = 0;
  }

  function record(state, enemies) {
    snapshots.push({ state: clone(state), enemies: clone(enemies) });
  }

  function undo() {
    if (snapshots.length === 0) return null;
    rollbacks += 1;
    return snapshots.pop();
  }

  function depth() {
    return snapshots.length;
  }

  function rollbackCount() {
    return rollbacks;
  }

  return { clear, record, undo, depth, rollbackCount };
}

module.exports = { createJournal };
