"use strict";

const { fail } = require("./lexer");

const HISTORY_LIMIT = 128;

function createJournal(limit = HISTORY_LIMIT) {
  let states = [];

  function push(snapshot) {
    if (states.length >= limit) states.shift();
    states.push(new Map(snapshot));
  }

  function depth() {
    return states.length;
  }

  function rollback(steps) {
    if (!Number.isInteger(steps) || steps < 0 || steps > states.length) {
      fail("ROLLBACK_RANGE");
    }
    if (steps === 0) return null;
    const index = states.length - steps;
    const snapshot = new Map(states[index]);
    states = states.slice(0, index);
    return snapshot;
  }

  return { push, depth, rollback };
}

module.exports = { HISTORY_LIMIT, createJournal };
