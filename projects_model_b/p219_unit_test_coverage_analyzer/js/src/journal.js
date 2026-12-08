"use strict";

const MAX_HISTORY = 10000;

function fail(code) {
  const error = new Error(code);
  error.code = code;
  return error;
}

function createJournal(limit = MAX_HISTORY) {
  const snapshots = [];

  function record(registry) {
    if (snapshots.length >= limit) {
      snapshots.shift();
    }
    snapshots.push(registry.snapshot());
  }

  function depth() {
    return snapshots.length;
  }

  function rollback(registry, steps) {
    if (steps <= 0) {
      throw fail("RANGE");
    }
    if (steps > snapshots.length) {
      throw fail("NO_HISTORY");
    }
    const index = snapshots.length - steps;
    registry.restore(snapshots[index]);
    snapshots.splice(index, snapshots.length - index);
    return snapshots.length;
  }

  return { record, depth, rollback };
}

module.exports = { createJournal, MAX_HISTORY };
