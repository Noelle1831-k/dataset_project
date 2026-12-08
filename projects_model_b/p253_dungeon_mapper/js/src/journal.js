"use strict";

const MAX_SNAPSHOTS = 64;

function createJournal() {
  let states = [];
  return {
    clear() {
      states = [];
    },

    size() {
      return states.length;
    },

    push(registry) {
      states.push(registry.snapshot());
      if (states.length > MAX_SNAPSHOTS) {
        states.shift();
      }
    },

    rollback(registry, steps) {
      let actual = 0;
      while (actual < steps && states.length > 0) {
        registry.restore(states.pop());
        actual += 1;
      }
      return actual;
    },
  };
}

module.exports = { createJournal, MAX_SNAPSHOTS };
