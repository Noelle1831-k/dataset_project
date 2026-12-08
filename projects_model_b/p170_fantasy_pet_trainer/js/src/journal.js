"use strict";

/** Undo journal factory holding snapshots from before each mutation. */

const HISTORY_CAP = 512;

function createJournal() {
  const snapshots = [];

  function depth() {
    return snapshots.length;
  }

  function record(registry) {
    snapshots.push(registry.snapshot());
    if (snapshots.length > HISTORY_CAP) {
      snapshots.shift();
    }
  }

  function canRollback(steps) {
    return steps >= 1 && steps <= snapshots.length;
  }

  function rollback(registry, steps) {
    if (!canRollback(steps)) return false;
    for (let index = 0; index < steps; index += 1) {
      registry.restore(snapshots.pop());
    }
    return true;
  }

  return { depth, record, canRollback, rollback };
}

module.exports = { HISTORY_CAP, createJournal };
