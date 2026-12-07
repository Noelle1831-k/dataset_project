"use strict";

// Snapshot stack supporting the ROLLBACK command.
function createJournal() {
  const snapshots = [];

  function record(registry) {
    snapshots.push(registry.clone());
  }

  function depth() {
    return snapshots.length;
  }

  function rollback(steps) {
    const available = depth();
    if (available === 0) {
      return null;
    }
    if (steps < 1 || steps > available) {
      return null;
    }
    const position = available - steps;
    const target = snapshots[position];
    snapshots.splice(position, steps);
    return target;
  }

  return { record, depth, rollback };
}

module.exports = { createJournal };
