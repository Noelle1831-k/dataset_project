"use strict";

const MAX_HISTORY = 64;

function createJournal() {
  const entries = [];

  function clear() {
    entries.length = 0;
  }

  function record(snapshot, action) {
    entries.push({ action, state: snapshot });
    if (entries.length > MAX_HISTORY) entries.shift();
  }

  function count() {
    return entries.length;
  }

  function take(steps) {
    if (steps < 1 || steps > entries.length) return undefined;
    const target = entries.length - steps;
    const snap = entries[target].state;
    entries.splice(target, entries.length - target);
    return snap;
  }

  function labels() {
    return entries.map((entry) => entry.action);
  }

  return { clear, record, count, take, labels };
}

module.exports = { createJournal, MAX_HISTORY };
