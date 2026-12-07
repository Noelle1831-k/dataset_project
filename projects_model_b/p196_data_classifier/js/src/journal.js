"use strict";

function createJournal() {
  const snapshots = [];

  function record(snapshot) {
    snapshots.push(snapshot);
    return snapshots.length;
  }

  function depth() {
    return snapshots.length;
  }

  function restore(steps) {
    const take = Math.min(steps, snapshots.length);
    if (take <= 0) {
      return { snapshot: null, restored: 0 };
    }
    const snapshot = snapshots[snapshots.length - take];
    snapshots.length -= take;
    return { snapshot, restored: take };
  }

  function clear() {
    snapshots.length = 0;
  }

  return { record, depth, restore, clear };
}

module.exports = { createJournal };
