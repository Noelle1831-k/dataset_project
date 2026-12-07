'use strict';

/** Create a bounded stack of full-state snapshots for undo. */
function createJournal(limit) {
  const capacity = limit === undefined ? 512 : limit;
  const snapshots = [];
  return {
    record(registry) {
      snapshots.push(registry.snapshot());
      if (snapshots.length > capacity) snapshots.shift();
    },
    depth() {
      return snapshots.length;
    },
    rollback(registry, count) {
      if (count < 1 || count > snapshots.length) return { ok: false, error: 'HISTORY' };
      for (let index = 0; index < count; index += 1) {
        const snapshot = snapshots.pop();
        registry.restore(snapshot);
      }
      return { ok: true, depth: snapshots.length };
    },
  };
}

module.exports = { createJournal };
