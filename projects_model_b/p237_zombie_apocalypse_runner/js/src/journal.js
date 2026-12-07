"use strict";

const JOURNAL_LIMIT = 32;

function createJournal(limit = JOURNAL_LIMIT) {
  const entries = [];

  function depth() {
    return entries.length;
  }

  function record(label, snapshot) {
    entries.push({ label, snapshot });
    while (entries.length > limit) {
      entries.shift();
    }
  }

  function canRollback(steps) {
    return steps >= 1 && steps <= depth();
  }

  function rollback(steps) {
    let state = null;
    const labels = [];
    for (let index = 0; index < steps; index += 1) {
      const entry = entries.pop();
      state = entry.snapshot;
      labels.push(entry.label);
    }
    return { state, labels };
  }

  return { record, depth, canRollback, rollback };
}

module.exports = { JOURNAL_LIMIT, createJournal };
