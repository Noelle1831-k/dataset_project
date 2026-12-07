"use strict";

const { LexError } = require("./lexer");

const MAX_ENTRIES = 64;

function createJournal(limit = MAX_ENTRIES) {
  // Bounded pre-state snapshot log used to replay undo operations.
  const entries = [];

  function depth() {
    return entries.length;
  }

  function record(label, state) {
    entries.push({ label, state });
    if (entries.length > limit) {
      entries.shift();
    }
  }

  function rollback(steps, registry) {
    // Restore the pre-state of the n-th most recent mutation.
    if (entries.length === 0) {
      throw new LexError("ROLLBACK_EMPTY");
    }
    if (steps < 1 || steps > entries.length) {
      throw new LexError("ROLLBACK_RANGE");
    }
    const snapshot = entries[entries.length - steps].state;
    entries.splice(entries.length - steps, steps);
    registry.load(snapshot);
    return {
      steps,
      shots: registry.countShots(),
      athletes: registry.countAthletes(),
    };
  }

  function labels() {
    return entries.map((entry) => entry.label);
  }

  return { depth, record, rollback, labels };
}

module.exports = { createJournal, MAX_ENTRIES };
