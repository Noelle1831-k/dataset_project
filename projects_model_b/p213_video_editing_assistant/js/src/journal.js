"use strict";

const { MAX_JOURNAL } = require("./domain");

function journalError(code) {
  const error = new Error(code);
  error.code = code;
  return error;
}

function createJournal(limit = MAX_JOURNAL) {
  const history = [];

  return {
    record(snapshot) {
      if (history.length >= limit) history.shift();
      history.push(snapshot.map((clip) => ({ ...clip })));
    },
    depth() {
      return history.length;
    },
    undo(steps) {
      if (history.length === 0) throw journalError("EMPTY");
      if (steps < 1 || steps > history.length) throw journalError("RANGE");
      const target = history.length - steps;
      const snapshot = history[target];
      history.splice(target);
      return snapshot;
    },
    clear() {
      history.splice(0);
    },
  };
}

module.exports = { createJournal };
