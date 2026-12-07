"use strict";

// Snapshot journal backing the ROLLBACK command.
function createJournal(capacity) {
  const limit = capacity === undefined ? 2048 : capacity;
  const snapshots = [];

  function capture(state) {
    // Record the state that existed before a mutation.
    snapshots.push(state);
    while (snapshots.length > limit) {
      snapshots.shift();
    }
  }

  function depth() {
    return snapshots.length;
  }

  function target(steps) {
    // Snapshot to restore for a rollback of `steps`.
    return snapshots[snapshots.length - steps];
  }

  function rewind(steps) {
    // Discard the newest `steps` snapshots after a successful restore.
    for (let index = 0; index < steps; index += 1) {
      snapshots.pop();
    }
    return snapshots.length;
  }

  function reset() {
    while (snapshots.length > 0) {
      snapshots.pop();
    }
    return snapshots.length;
  }

  return { capture, depth, target, rewind, reset };
}

module.exports = { createJournal };
