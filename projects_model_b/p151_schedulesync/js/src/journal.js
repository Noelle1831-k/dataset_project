'use strict';
// Transactional snapshot history and deterministic rollback replay.
function createJournal() {
  const snapshots = [];
  return {
    depth() {
      return snapshots.length;
    },
    capture(registry) {
      snapshots.push(registry.snapshot());
    },
    rollback(registry, steps) {
      if (steps <= 0 || snapshots.length < steps) {
        return false;
      }
      const state = snapshots[snapshots.length - steps];
      registry.restore(state);
      snapshots.splice(snapshots.length - steps, steps);
      return true;
    },
    clear() {
      snapshots.length = 0;
    },
    replayDepths() {
      return snapshots.map((_state, index) => index + 1);
    },
  };
}

module.exports = { createJournal };
