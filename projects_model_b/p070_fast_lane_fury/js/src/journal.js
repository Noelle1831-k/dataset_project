"use strict";

function createJournal() {
  const events = [];
  const snapshots = [];
  return {
    record(event, id, registry) {
      events.push({ event, id });
      snapshots.push(registry.snapshot());
    },
    depth() {
      return snapshots.length;
    },
    lastEvent() {
      return events.length > 0 ? events[events.length - 1] : null;
    },
    rollback(steps) {
      if (steps < 1 || steps > snapshots.length) return null;
      let target = null;
      for (let count = 0; count < steps; count += 1) {
        target = snapshots.pop();
        events.pop();
      }
      return target;
    },
    clear() {
      events.length = 0;
      snapshots.length = 0;
    },
  };
}

module.exports = { createJournal };
