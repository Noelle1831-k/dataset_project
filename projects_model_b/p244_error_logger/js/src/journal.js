"use strict";

function createJournal() {
  const snapshots = [];

  function record(snapshot) {
    snapshots.push(snapshot);
  }

  function size() {
    return snapshots.length;
  }

  function isEmpty() {
    return snapshots.length === 0;
  }

  function rewind(steps) {
    if (steps < 1 || steps > snapshots.length) return null;
    const index = snapshots.length - steps;
    const target = snapshots[index];
    snapshots.length = index;
    return target;
  }

  function depth() {
    return snapshots.length;
  }

  return { record, size, isEmpty, rewind, depth };
}

module.exports = { createJournal };
