"use strict";

function createJournal() {
  const states = [];

  function checkpoint(registry) {
    states.push(registry.snapshot());
  }

  function depth() {
    return states.length;
  }

  function canRollback(steps) {
    return steps >= 1 && steps <= states.length;
  }

  function rollback(registry, steps) {
    if (steps < 1 || steps > states.length) return null;
    let restored;
    for (let index = 0; index < steps; index += 1) {
      restored = states.pop();
    }
    if (restored === undefined) return null;
    registry.restore(restored);
    return states.length;
  }

  return { checkpoint, depth, canRollback, rollback };
}

module.exports = { createJournal };
