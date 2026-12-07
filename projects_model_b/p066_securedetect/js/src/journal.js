"use strict";

const { LexError } = require("./lexer");

function createJournal() {
  const snapshots = [];
  return {
    record(registry) {
      snapshots.push(registry.clone());
    },

    depth() {
      return snapshots.length;
    },

    rollback(registry, steps) {
      if (steps > snapshots.length) {
        throw new LexError("ROLLBACK_RANGE");
      }
      if (steps === 0) {
        return 0;
      }
      const index = snapshots.length - steps;
      const snapshot = snapshots[index];
      registry.restore(snapshot);
      snapshots.splice(index, snapshots.length - index);
      return steps;
    },
  };
}

module.exports = { createJournal };
