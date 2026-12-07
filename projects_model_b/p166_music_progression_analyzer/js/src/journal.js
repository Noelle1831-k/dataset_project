"use strict";

const MAX_HISTORY = 1024;

function createJournal(limit = MAX_HISTORY) {
  const entries = [];
  return {
    record(snapshot) {
      if (entries.length >= limit) entries.shift();
      entries.push(snapshot);
    },
    count() { return entries.length; },
    canRollback(steps) { return steps >= 1 && steps <= entries.length; },
    rollback(registry, steps) {
      const index = entries.length - steps;
      const snapshot = entries[index];
      entries.splice(index, steps);
      registry.restore(snapshot);
      return snapshot;
    },
  };
}

module.exports = { createJournal, MAX_HISTORY };
