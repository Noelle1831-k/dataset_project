"use strict";

function createJournal(capacity) {
  const limit = capacity === undefined ? 256 : capacity;
  const entries = [];
  return {
    reset: function () {
      entries.length = 0;
    },
    count: function () {
      return entries.length;
    },
    record: function (registry) {
      if (entries.length >= limit) entries.shift();
      entries.push(registry.snapshot());
    },
    rollback: function (registry, steps) {
      if (steps < 1 || steps > entries.length) return false;
      const snapshot = entries[entries.length - steps];
      registry.restore(snapshot);
      entries.splice(entries.length - steps, steps);
      return true;
    }
  };
}

module.exports = { createJournal };
