"use strict";

// LIFO snapshot journal backing the ROLLBACK command.

const { cloneTrack } = require("./domain");

function createJournal() {
  const snapshots = [];
  let revisions = 0;

  function copyState(state) {
    const copied = new Map();
    state.forEach((track, id) => {
      copied.set(id, cloneTrack(track));
    });
    return copied;
  }

  function record(state) {
    // Store a private copy so later mutations cannot touch the snapshot.
    snapshots.push(copyState(state));
    revisions += 1;
  }

  function depth() {
    return snapshots.length;
  }

  function totalRevisions() {
    return revisions;
  }

  function rewind(steps) {
    if (steps <= 0) {
      return new Map();
    }
    let restored = new Map();
    for (let i = 0; i < steps; i += 1) {
      restored = snapshots.pop();
    }
    return restored;
  }

  return { record, depth, totalRevisions, rewind };
}

module.exports = { createJournal };
