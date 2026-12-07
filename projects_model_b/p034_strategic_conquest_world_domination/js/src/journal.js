"use strict";

function createJournal(limit = 64) {
  const entries = [];

  function push(label, state) {
    entries.push({ label, state });
    if (entries.length > limit) entries.shift();
  }

  function rollback(steps) {
    if (steps < 1 || steps > entries.length) return null;
    const state = entries[entries.length - steps].state;
    entries.splice(entries.length - steps, steps);
    return state;
  }

  function length() {
    return entries.length;
  }

  function labels() {
    return entries.map((entry) => entry.label);
  }

  return { push, rollback, length, labels };
}

module.exports = { createJournal };
