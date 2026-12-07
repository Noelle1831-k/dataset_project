"use strict";

function createJournal() {
  const entries = [];

  function record(snapshot, label) {
    entries.push({ label, snapshot });
  }

  function size() {
    return entries.length;
  }

  function canRewind(steps) {
    return steps > 0 && steps <= entries.length;
  }

  function rewind(steps) {
    const target = entries.length - steps;
    const snapshot = entries[target].snapshot;
    entries.splice(target, entries.length - target);
    return snapshot;
  }

  function lastLabel() {
    return entries.length === 0 ? "none" : entries[entries.length - 1].label;
  }

  return { entries, record, size, canRewind, rewind, lastLabel };
}

module.exports = { createJournal };
