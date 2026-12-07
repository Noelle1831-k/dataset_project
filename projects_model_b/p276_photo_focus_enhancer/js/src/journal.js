"use strict";

const { LIMITS } = require("./domain");

function createJournal(limit = LIMITS.journalLimit) {
  const frames = new Map();
  let records = 0;

  function record(ident, samples) {
    if (!frames.has(ident)) {
      frames.set(ident, []);
    }
    const stack = frames.get(ident);
    stack.push(samples.slice());
    if (stack.length > limit) {
      stack.shift();
    }
    records += 1;
    return stack.length;
  }

  function depth(ident) {
    const stack = frames.get(ident);
    return stack ? stack.length : 0;
  }

  function undo(ident, steps) {
    const stack = frames.get(ident);
    if (!stack || steps < 1 || steps > stack.length) {
      return null;
    }
    let snapshot = null;
    for (let step = 0; step < steps; step += 1) {
      snapshot = stack.pop();
    }
    records += steps;
    return snapshot;
  }

  function forget(ident) {
    if (!frames.has(ident)) {
      return false;
    }
    frames.delete(ident);
    return true;
  }

  return { record, depth, undo, forget };
}

module.exports = { createJournal };
