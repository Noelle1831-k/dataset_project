"use strict";

function createJournal() {
  const entries = [];

  return {
    record(snapshot) {
      entries.push(snapshot);
    },

    size() {
      return entries.length;
    },

    isEmpty() {
      return entries.length === 0;
    },

    rollback(registry, steps) {
      let reverted = 0;
      while (reverted < steps && entries.length > 0) {
        const snapshot = entries.pop();
        registry.restore(snapshot);
        reverted += 1;
      }
      return reverted;
    },
  };
}

module.exports = { createJournal };
