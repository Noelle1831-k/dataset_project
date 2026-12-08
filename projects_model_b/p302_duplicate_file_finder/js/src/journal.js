"use strict";

function createJournal() {
  const entries = [];

  function record(label, snapshot) {
    entries.push({ label, snapshot });
  }

  function empty() {
    return entries.length === 0;
  }

  function size() {
    return entries.length;
  }

  function labels() {
    return entries.map((entry) => entry.label);
  }

  function rollback(steps, restore) {
    let applied = 0;
    while (applied < steps && entries.length > 0) {
      const entry = entries.pop();
      restore(entry.snapshot);
      applied += 1;
    }
    return applied;
  }

  return { record, empty, size, labels, rollback };
}

module.exports = { createJournal };
