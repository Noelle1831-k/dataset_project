"use strict";

const MAX_JOURNAL = 10000;

function createJournal() {
  const entries = [];

  function size() {
    return entries.length;
  }

  function record(snapshot) {
    if (entries.length >= MAX_JOURNAL) {
      entries.shift();
    }
    entries.push(snapshot);
  }

  function rewind(requested) {
    const applied = Math.min(requested, entries.length);
    if (applied === 0) {
      return { applied: 0, target: null };
    }
    const targetIndex = entries.length - applied;
    const target = entries[targetIndex];
    entries.splice(targetIndex, entries.length - targetIndex);
    return { applied, target };
  }

  function clear() {
    entries.splice(0, entries.length);
  }

  return { size, record, rewind, clear };
}

module.exports = { createJournal };
