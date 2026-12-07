"use strict";

const CAPACITY = 128;

function createJournal(limit = CAPACITY) {
  const snapshots = [];

  function capacity() {
    return limit;
  }

  function size() {
    return snapshots.length;
  }

  function record(registry) {
    if (snapshots.length >= limit) {
      snapshots.shift();
    }
    snapshots.push(registry.snapshot());
  }

  function rollback(n, registry) {
    if (n < 1 || n > snapshots.length) {
      return false;
    }
    registry.restore(snapshots[snapshots.length - n]);
    snapshots.splice(snapshots.length - n, n);
    return true;
  }

  return { capacity, size, record, rollback };
}

module.exports = { createJournal };
