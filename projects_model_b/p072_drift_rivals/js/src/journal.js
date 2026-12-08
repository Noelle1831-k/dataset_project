"use strict";

function createJournal() {
  const entries = [];

  function record(before, action) {
    entries.push({ before, action });
  }

  function size() {
    return entries.length;
  }

  function rewind(steps) {
    if (steps < 1 || steps > entries.length) return undefined;
    const target = entries[entries.length - steps].before;
    entries.splice(entries.length - steps, steps);
    return target;
  }

  function actions() {
    return entries.map((entry) => entry.action);
  }

  return { entries, record, size, rewind, actions };
}

module.exports = { createJournal };
