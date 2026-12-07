/* Bounded mutation journal with clone-based restoration. */
"use strict";

const { FlowError } = require("./domain");

function createJournal(limit = 512) {
  const states = [];

  const journal = {
    record(registry) {
      if (states.length >= limit) states.shift();
      states.push(registry.snapshot());
    },
    depth() {
      return states.length;
    },
    rollback(count) {
      if (count < 0 || count > states.length) throw new FlowError("RANGE");
      if (count === 0) return null;
      const index = states.length - count;
      const restored = states[index].snapshot();
      states.length = index;
      return restored;
    },
  };
  return journal;
}

module.exports = { createJournal };
