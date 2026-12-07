"use strict";

function createJournal() {
  const snapshots = [];
  return {
    depth() { return snapshots.length; },
    capture(registry) { snapshots.push(registry.snapshot()); },
    canUndo(steps) {
      if (snapshots.length === 0) return "EMPTY";
      if (steps === null || steps < 1 || steps > snapshots.length) return "RANGE";
      return null;
    },
    undo(registry, steps) {
      const code = this.canUndo(steps);
      if (code !== null) return code;
      const target = snapshots[snapshots.length - steps];
      registry.restore(target);
      snapshots.splice(snapshots.length - steps, steps);
      return null;
    },
    clear() { snapshots.length = 0; },
    lastSize() {
      if (snapshots.length === 0) return 0;
      const last = snapshots[snapshots.length - 1];
      return Object.keys(last.athletes).length + Object.keys(last.records).length;
    }
  };
}

module.exports = { createJournal };
