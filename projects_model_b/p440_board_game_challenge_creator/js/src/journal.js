"use strict";

const MAX_DEPTH = 200;

// Bounded snapshot stack used for chained rollback replay.
function createJournal(limit = MAX_DEPTH) {
  const snaps = [];

  function record(snapshot) {
    snaps.push(snapshot);
    if (snaps.length > limit) {
      snaps.shift();
    }
  }

  function depth() {
    return snaps.length;
  }

  function clear() {
    snaps.length = 0;
  }

  function undo(steps) {
    if (snaps.length === 0) {
      return { snapshot: null, code: "EMPTY" };
    }
    if (steps < 1 || steps > MAX_DEPTH) {
      return { snapshot: null, code: "RANGE" };
    }
    if (steps > snaps.length) {
      return { snapshot: null, code: "RANGE" };
    }
    let target = null;
    for (let i = 0; i < steps; i += 1) {
      target = snaps.pop();
    }
    return { snapshot: target, code: "" };
  }

  function describe() {
    return "depth=" + snaps.length + " max=" + (limit || 0);
  }

  return { record, depth, clear, undo, describe };
}

module.exports = { createJournal, MAX_DEPTH };
