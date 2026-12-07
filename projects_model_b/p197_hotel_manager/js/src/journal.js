"use strict";

// FIFO checkpoints of immutable state copies.
const { JOURNAL_LIMIT, cloneState } = require("./domain");

function createJournal() {
  const snapshots = [];

  function clear() {
    snapshots.length = 0;
  }

  function capture(state) {
    snapshots.push(cloneState(state));
    if (snapshots.length > JOURNAL_LIMIT) {
      snapshots.shift();
    }
  }

  function rollback(steps) {
    if (steps < 1 || steps > snapshots.length) {
      return undefined;
    }
    const index = snapshots.length - steps;
    const restored = cloneState(snapshots[index]);
    snapshots.splice(index, steps);
    return restored;
  }

  function size() {
    return snapshots.length;
  }

  return { clear, capture, rollback, size };
}

module.exports = { createJournal };
