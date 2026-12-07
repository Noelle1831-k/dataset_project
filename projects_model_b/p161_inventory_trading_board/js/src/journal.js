"use strict";

// Bounded transaction journal with snapshot capture and replay rollback.
const domain = require("./domain");

function createJournal() {
  const snaps = [];

  function capture(registry) {
    if (snaps.length >= domain.MAX_JOURNAL) {
      snaps.shift();
    }
    snaps.push(registry.snapshot());
  }

  function depth() {
    return snaps.length;
  }

  function canReplay(steps) {
    return steps >= 1 && steps <= snaps.length;
  }

  function rollback(registry, steps) {
    const stored = snaps.length;
    if (steps > stored) {
      return { depth: null, error: "ERR EMPTY depth=" + stored };
    }
    const target = stored - steps;
    registry.restore(snaps[target]);
    snaps.length = target;
    return { depth: target, error: null };
  }

  return { capture, depth, canReplay, rollback };
}

module.exports = { createJournal };
