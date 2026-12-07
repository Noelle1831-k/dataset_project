"use strict";

const { MAX_JOURNAL } = require("./domain");

function createJournal() {
  const stack = [];

  function depth() {
    return stack.length;
  }

  function record(snap) {
    stack.push(snap);
    if (stack.length > MAX_JOURNAL) {
      stack.shift();
    }
  }

  function rewind(steps) {
    if (steps < 1 || steps > stack.length) return null;
    const index = stack.length - steps;
    const target = stack[index];
    stack.length = index;
    return target;
  }

  function restoreInto(registry, steps) {
    const snap = rewind(steps);
    if (snap === null) return null;
    registry.restore(snap);
    return snap;
  }

  function describe(steps, records) {
    return "OK ROLLBACK " + steps + " restored=" + records + " depth=" + stack.length;
  }

  return { depth, record, rewind, restoreInto, describe };
}

module.exports = { createJournal };
