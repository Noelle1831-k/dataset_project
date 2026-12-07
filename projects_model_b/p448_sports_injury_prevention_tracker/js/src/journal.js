"use strict";

function createJournal(registry) {
  const entries = [];

  function record(snapshot, label) {
    entries.push({ label, snapshot });
  }

  function depth() {
    return entries.length;
  }

  function rollback(steps) {
    if (entries.length === 0) {
      return { reverted: 0, remaining: 0, err: "NO_HISTORY" };
    }
    const count = Math.min(steps, entries.length);
    const target = entries.length - count;
    registry.restore(entries[target].snapshot);
    entries.splice(target, entries.length - target);
    return { reverted: count, remaining: entries.length, err: null };
  }

  function labels() {
    return entries.map((entry) => entry.label);
  }

  return { record, depth, rollback, labels };
}

module.exports = { createJournal };
