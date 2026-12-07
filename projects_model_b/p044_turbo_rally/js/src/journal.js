'use strict';

// Bounded transaction journal recording pre-mutation snapshots.
const MAX_DEPTH = 256;

function createJournal(registry) {
  const snapshots = [];
  const labels = [];

  return {
    capture(label) {
      if (snapshots.length >= MAX_DEPTH) {
        snapshots.shift();
        labels.shift();
      }
      snapshots.push(registry.snapshot());
      labels.push(label);
    },
    depth() {
      return snapshots.length;
    },
    rollback(steps) {
      if (steps < 1 || steps > snapshots.length) {
        return { ok: false, depth: snapshots.length };
      }
      const target = snapshots.length - steps;
      const state = snapshots[target];
      snapshots.length = target;
      labels.length = target;
      registry.restore(state);
      return { ok: true, depth: snapshots.length };
    },
    recentLabels(limit) {
      const count = limit === undefined ? 3 : limit;
      const start = Math.max(0, labels.length - count);
      return labels.slice(start);
    },
  };
}

module.exports = { createJournal, MAX_DEPTH };
