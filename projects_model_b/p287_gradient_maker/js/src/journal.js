"use strict";

const MAX_DEPTH = 1000;

function createJournal(registry) {
  /** LIFO stack of complete pre-mutation registry snapshots. */
  const snapshots = [];
  return {
    record() {
      snapshots.push(registry.clone());
      if (snapshots.length > MAX_DEPTH) {
        snapshots.shift();
      }
    },
    rollback(steps) {
      let applied = 0;
      while (applied < steps && snapshots.length > 0) {
        const state = snapshots.pop();
        registry.restore(state);
        applied += 1;
      }
      return applied;
    },
    depth() {
      return snapshots.length;
    },
  };
}

module.exports = { createJournal, MAX_DEPTH };
