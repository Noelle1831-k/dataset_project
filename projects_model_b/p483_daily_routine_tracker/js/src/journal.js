"use strict";

const MAX_SNAPSHOTS = 64;

function createJournal() {
  let snapshots = [];

  function record(registry) {
    if (snapshots.length >= MAX_SNAPSHOTS) snapshots.shift();
    snapshots.push(registry.snapshot());
  }

  function rollback(registry) {
    if (snapshots.length === 0) return null;
    const snapshot = snapshots.pop();
    registry.restore(snapshot);
    return registry.getVersion();
  }

  function depth() {
    return snapshots.length;
  }

  return { record, rollback, depth, max: MAX_SNAPSHOTS };
}

module.exports = { createJournal };
