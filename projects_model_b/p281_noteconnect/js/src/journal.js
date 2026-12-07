"use strict";

const { cloneNotes } = require("./domain");

class JournalError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function createJournal(limit = 10000) {
  const history = [];

  function record(notes) {
    history.push(cloneNotes(notes));
    if (history.length > limit) {
      history.shift();
    }
  }

  function depth() {
    return history.length;
  }

  function rollback(steps, registry) {
    if (!Number.isInteger(steps) || steps < 1 || steps > history.length) {
      throw new JournalError("RANGE");
    }
    const target = history[history.length - steps];
    history.splice(history.length - steps, steps);
    registry.restore(target);
  }

  function clear() {
    history.length = 0;
  }

  return { record, depth, rollback, clear };
}

module.exports = { JournalError, createJournal };
