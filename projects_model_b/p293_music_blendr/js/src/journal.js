"use strict";

const HISTORY_LIMIT = 100;

function createJournal(limit = HISTORY_LIMIT) {
  const states = [];

  function checkpoint(registry) {
    if (states.length >= limit) states.shift();
    states.push(registry.exportState());
  }

  function depth() {
    return states.length;
  }

  function rollback(registry, steps) {
    if (states.length === 0) return 0;
    let undone = 0;
    while (undone < steps && states.length > 0) {
      const state = states.pop();
      registry.restoreState(state);
      undone += 1;
    }
    return undone;
  }

  return { checkpoint, depth, rollback };
}

module.exports = { createJournal, HISTORY_LIMIT };
