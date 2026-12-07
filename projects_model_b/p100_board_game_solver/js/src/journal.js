"use strict";

function createJournal() {
  let snapshots = [];
  let cursor = -1;

  function reset(snapshot) {
    // A fresh root snapshot makes the current state rollback step zero.
    snapshots = [snapshot];
    cursor = 0;
  }

  function record(snapshot) {
    if (cursor < snapshots.length - 1) {
      snapshots = snapshots.slice(0, cursor + 1);
    }
    snapshots.push(snapshot);
    cursor = snapshots.length - 1;
  }

  function available() {
    return cursor;
  }

  function undo(steps) {
    if (snapshots.length === 0) {
      return { snapshot: null, err: "EMPTY" };
    }
    if (steps < 1 || steps > cursor) {
      return { snapshot: null, err: "RANGE" };
    }
    cursor -= steps;
    return { snapshot: snapshots[cursor], err: null };
  }

  return { reset, record, available, undo };
}

module.exports = { createJournal };
