"use strict";
// Snapshot journal: commit post-operation states and replay rollbacks.
const MAX_SNAPSHOTS = 1600;

function createJournal() {
  let snapshots = [];

  function reset(snapshot) {
    snapshots = [snapshot];
    return 0;
  }

  function commit(snapshot) {
    if (snapshots.length >= MAX_SNAPSHOTS) snapshots.splice(1, 1);
    snapshots.push(snapshot);
    return snapshots.length - 1;
  }

  function undo(steps) {
    const target = snapshots.length - 1 - steps;
    if (target < 0) return null;
    const snapshot = snapshots[target];
    snapshots = snapshots.slice(0, target + 1);
    return snapshot;
  }

  function revision() {
    return snapshots.length - 1;
  }

  function count() {
    return snapshots.length;
  }

  return { reset, commit, undo, revision, count };
}

module.exports = { createJournal, MAX_SNAPSHOTS };
