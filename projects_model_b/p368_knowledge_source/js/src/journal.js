"use strict";

function createJournal() {
  const snapshots = [];

  function record(snapshot) {
    snapshots.push(snapshot);
  }

  function depth() {
    return snapshots.length;
  }

  function canRestore(steps) {
    return steps >= 1 && steps <= snapshots.length;
  }

  function latestVersion() {
    if (snapshots.length === 0) {
      return null;
    }
    return snapshots[snapshots.length - 1].version;
  }

  function restore(steps) {
    if (!canRestore(steps)) {
      return null;
    }
    const target = snapshots[snapshots.length - steps];
    snapshots.splice(snapshots.length - steps, steps);
    return target;
  }

  function clear() {
    snapshots.length = 0;
  }

  return { record, depth, canRestore, latestVersion, restore, clear };
}

module.exports = { createJournal };
