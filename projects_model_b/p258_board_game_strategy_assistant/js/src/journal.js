"use strict";

function createJournal() {
  let entries = [];

  function clear() {
    entries = [];
  }

  function record(label, state) {
    entries.push({ label, state });
  }

  function depth() {
    return entries.length;
  }

  function rewind(steps) {
    if (steps < 1 || steps > entries.length) {
      return null;
    }
    const index = entries.length - steps;
    const entry = entries[index];
    entries.splice(index);
    return entry;
  }

  function labels() {
    return entries.map((entry) => entry.label);
  }

  function lastLabel() {
    return entries.length === 0 ? null : entries[entries.length - 1].label;
  }

  function dropOldest(count = 1) {
    if (count > 0) {
      entries.splice(0, count);
    }
  }

  return { clear, record, depth, rewind, labels, lastLabel, dropOldest };
}

module.exports = { createJournal };
