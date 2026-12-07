"use strict";

function createJournal() {
  const limit = 256;
  let snapshots = [];

  function clear() {
    snapshots = [];
  }

  function record(snapshot) {
    snapshots.push(snapshot);
    if (snapshots.length > limit) snapshots.shift();
  }

  function count() {
    return snapshots.length;
  }

  function rewind(steps) {
    if (!snapshots.length) return null;
    if (steps < 1 || steps > snapshots.length) return null;
    const index = snapshots.length - steps;
    const state = snapshots[index];
    snapshots = snapshots.slice(0, index);
    return state;
  }

  return { clear, record, count, rewind };
}

module.exports = { createJournal };
