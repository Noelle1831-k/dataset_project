"use strict";

const { DomainError } = require("./domain");
const MAX_HISTORY = 1000;

function createJournal() {
  const snapshots = [];

  function record(registry) {
    snapshots.push(registry.capture());
    if (snapshots.length > MAX_HISTORY) {
      snapshots.shift();
    }
  }

  function rollback(registry, steps) {
    if (steps < 0 || steps > snapshots.length) {
      throw new DomainError("RANGE");
    }
    for (let index = 0; index < steps; index += 1) {
      registry.restore(snapshots.pop());
    }
    return snapshots.length;
  }

  return { record, rollback, depth: () => snapshots.length };
}

module.exports = { createJournal, MAX_HISTORY };
