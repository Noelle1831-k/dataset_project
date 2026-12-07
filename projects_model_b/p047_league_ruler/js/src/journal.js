"use strict";

// Replayable pre-mutation snapshots for exact rollback.

const { fail } = require("./lexer");

function createJournal() {
  const snapshots = [];

  function capture(registry) {
    return registry.exportState();
  }

  function commit(snapshot) {
    snapshots.push(snapshot);
  }

  function depth() {
    return snapshots.length;
  }

  function rollback(registry, steps) {
    if (steps < 1 || steps > snapshots.length) {
      fail("ROLLBACK");
    }
    const target = snapshots[snapshots.length - steps];
    registry.restoreState(target);
    snapshots.splice(snapshots.length - steps, steps);
    return `OK ROLLBACK steps=${steps} remaining=${snapshots.length}`;
  }

  return { capture, commit, depth, rollback };
}

module.exports = { createJournal };
