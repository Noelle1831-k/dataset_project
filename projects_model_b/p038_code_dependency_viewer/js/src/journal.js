"use strict";

const { fail } = require("./lexer");

function createJournal() {
  let history = [];

  function record(registry) {
    history.push(registry.snapshot());
  }

  function size() {
    return history.length;
  }

  function rollback(registry, steps) {
    if (steps < 1 || steps > 100) {
      fail("RANGE", "steps=" + steps);
    }
    if (steps > history.length) {
      fail("NOT_ENOUGH", `history=${history.length} requested=${steps}`);
    }
    const snapshot = history[history.length - steps];
    registry.restore(snapshot);
    history.splice(history.length - steps, steps);
    return steps;
  }

  return { record, size, rollback };
}

module.exports = { createJournal };
