"use strict";

/** Snapshot journal: records mutation states and replays them for ROLLBACK. */

const MAX_SNAPSHOTS = 200;

function createJournal(registry) {
  const snapshots = [registry.snapshot()];

  function depth() {
    /** How many mutations can currently be undone. */
    return snapshots.length - 1;
  }

  function record(current) {
    /** Append the post-mutation state, dropping the oldest undo step if full. */
    snapshots.push(current.snapshot());
    if (snapshots.length > MAX_SNAPSHOTS) {
      snapshots.splice(1, 1);
    }
  }

  function rollback(current, steps) {
    /** Restore the state `steps` mutations ago; null when history is too short. */
    if (steps < 1 || steps > depth()) {
      return null;
    }
    const target = snapshots.length - 1 - steps;
    const restored = current.restore(snapshots[target]);
    snapshots.length = target + 1;
    return restored;
  }

  return { depth, record, rollback };
}

module.exports = { createJournal };
