"use strict";

const JOURNAL_CAPACITY = 64;

function createJournal(capacity = JOURNAL_CAPACITY) {
  const snapshots = [];

  return {
    capture(registry) {
      snapshots.push(registry.snapshot());
      if (snapshots.length > capacity) snapshots.shift();
    },
    size() {
      return snapshots.length;
    },
    rollback(amount = 1) {
      if (snapshots.length === 0) return { ok: false, error: "EMPTY" };
      const wanted = Math.min(amount, snapshots.length);
      let state = null;
      for (let index = 0; index < wanted; index += 1) {
        state = snapshots.pop();
        if (index + 1 < wanted) continue;
      }
      return { ok: true, state, restored: wanted };
    },
  };
}

module.exports = { createJournal, JOURNAL_CAPACITY };
