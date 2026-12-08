"use strict";

const MAX_SNAPSHOTS = 2000;

function createJournal() {
  const entries = [];
  return {
    clear() {
      entries.length = 0;
    },
    record(snapshot) {
      if (entries.length >= MAX_SNAPSHOTS) {
        entries.shift();
      }
      entries.push(snapshot);
    },
    restore(registry) {
      if (entries.length === 0) {
        return false;
      }
      const snapshot = entries.pop();
      registry.restore(snapshot);
      return true;
    },
    depth() {
      return entries.length;
    },
  };
}

module.exports = { MAX_SNAPSHOTS, createJournal };
