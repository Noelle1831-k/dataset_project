"use strict";

const { DomainError, MAX_HISTORY } = require("./domain");

function createJournal(limit = MAX_HISTORY) {
  // Snapshots are captured before each committed mutation.
  const snapshots = [];

  return {
    record(snapshot) {
      snapshots.push(snapshot);
      if (snapshots.length > limit) {
        snapshots.shift();
      }
    },
    depth() {
      return snapshots.length;
    },
    rollback(steps, registry) {
      if (steps <= 0) {
        throw new DomainError("RANGE");
      }
      if (snapshots.length === 0) {
        throw new DomainError("STATE");
      }
      if (steps > snapshots.length) {
        throw new DomainError("RANGE");
      }
      const target = snapshots[snapshots.length - steps];
      registry.restore(target);
      snapshots.splice(snapshots.length - steps, steps);
      return steps;
    },
  };
}

module.exports = { createJournal };
