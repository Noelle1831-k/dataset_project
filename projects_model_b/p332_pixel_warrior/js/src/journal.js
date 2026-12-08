"use strict";

function createJournal() {
  let entries = [];

  function clear() {
    entries = [];
  }

  function size() {
    return entries.length;
  }

  function record(state, items) {
    const stateCopy = { ...state, upgrades: { ...state.upgrades } };
    entries.push({ state: stateCopy, items: items.map((enemy) => ({ ...enemy })) });
  }

  function rollback(steps) {
    if (steps < 1 || steps > entries.length) {
      return null;
    }
    const index = entries.length - steps;
    const snapshot = entries[index];
    entries = entries.slice(0, index);
    return snapshot;
  }

  return { clear, size, record, rollback };
}

module.exports = { createJournal };
