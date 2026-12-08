"use strict";
// Bounded snapshot journal supporting deterministic multi-step undo.
function createJournal() {
  let snapshots = [];
  let revisions = 0;
  return {
    clear() { snapshots = []; revisions = 0; },
    record(snapshot) {
      snapshots.push(snapshot);
      revisions += 1;
      if (snapshots.length > 50) snapshots.shift();
    },
    size() { return snapshots.length; },
    rewind(steps) {
      if (steps < 1 || steps > snapshots.length) return null;
      const index = snapshots.length - steps;
      const target = snapshots[index];
      snapshots = snapshots.slice(0, index);
      return target;
    },
    revisions() { return revisions; },
  };
}

module.exports = { createJournal };
