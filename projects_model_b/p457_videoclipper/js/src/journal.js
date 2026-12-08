"use strict";

function createJournal() {
  const snapshots = [Object.create(null)];
  let current = 0;

  function revision() {
    return current;
  }

  function canRestore(target) {
    return target >= 0 && target <= current;
  }

  function commit(snapshot) {
    current += 1;
    snapshots[current] = snapshot;
    snapshots.length = current + 1;
    return current;
  }

  function snapshotAt(target) {
    return canRestore(target) ? snapshots[target] : undefined;
  }

  function rollback(target) {
    if (!canRestore(target)) return undefined;
    const selected = snapshots[target];
    snapshots.length = target + 1;
    current = target;
    return selected;
  }

  function depth() {
    return snapshots.length;
  }

  return { revision, canRestore, commit, snapshotAt, rollback, depth };
}

module.exports = { createJournal };
