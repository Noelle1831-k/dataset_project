"use strict";

const { CommandError } = require("./lexer");

function createJournal() {
  const checkpoints = [];

  function record(snapshot) {
    checkpoints.push(Object.assign(Object.create(null), snapshot));
  }

  function size() {
    return checkpoints.length;
  }

  function restoreLast() {
    if (checkpoints.length === 0) {
      throw new CommandError("HISTORY");
    }
    return checkpoints.pop();
  }

  function peekSteps(steps) {
    if (steps < 0) {
      throw new CommandError("RANGE");
    }
    if (steps > checkpoints.length) {
      throw new CommandError("HISTORY");
    }
  }

  function discardAll() {
    while (checkpoints.length > 0) {
      checkpoints.pop();
    }
  }

  return { record, size, restoreLast, peekSteps, discardAll };
}

module.exports = { createJournal };
