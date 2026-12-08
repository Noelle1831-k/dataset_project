"use strict";

const { DomainError } = require("./domain");

const MAX_HISTORY = 1000;

function createJournal() {
  // Checkpoints are pre-images; rollback never records a compensating mutation.
  const snapshots = [];

  function depth() {
    return snapshots.length;
  }

  function record(state) {
    if (snapshots.length >= MAX_HISTORY) {
      snapshots.shift();
    }
    snapshots.push(new Map(state));
  }

  function rollback(registry, steps) {
    if (steps < 1) {
      throw new DomainError("RANGE");
    }
    if (steps > snapshots.length) {
      throw new DomainError("JOURNAL_DEPTH");
    }
    for (let index = 0; index < steps; index += 1) {
      registry.restore(snapshots.pop());
    }
    return snapshots.length;
  }

  function clear() {
    snapshots.length = 0;
  }

  return { depth, record, rollback, clear };
}

module.exports = { MAX_HISTORY, createJournal };
