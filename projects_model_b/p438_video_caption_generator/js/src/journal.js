"use strict";
// Snapshot journal enabling newest-first inverse replay.

function createJournal() {
  const entries = [];

  function record(entry) {
    entries.push(entry);
  }

  function depth() {
    return entries.length;
  }

  function peek() {
    return entries.length === 0 ? undefined : entries[entries.length - 1];
  }

  function rollback(steps, inverse) {
    if (steps < 0 || steps > entries.length) {
      return { applied: null, error: "RANGE" };
    }
    let applied = 0;
    while (applied < steps) {
      const entry = entries.pop();
      const problem = inverse(entry);
      if (problem !== null) return { applied: null, error: problem };
      applied += 1;
    }
    return { applied, error: null };
  }

  function clear() {
    entries.length = 0;
  }

  function list() {
    return entries.slice();
  }

  return { record, depth, peek, rollback, clear, entries: list };
}

module.exports = { createJournal };
