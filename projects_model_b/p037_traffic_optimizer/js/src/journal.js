"use strict";
const MAX_HISTORY = 1000;

function createJournal() {
  const stack = [];
  let depth = 0;

  function remember(registry) {
    stack.push(registry.snapshot());
    if (stack.length > MAX_HISTORY) stack.shift();
  }

  function discard() {
    stack.pop();
  }

  function rollback(registry, steps) {
    if (steps <= 0) throw new Error("ARG");
    if (steps > stack.length) throw new Error("NO_HISTORY");
    let state = null;
    for (let index = 0; index < steps; index += 1) state = stack.pop();
    registry.restore(state);
    depth = stack.length;
    return [`OK ROLLBACK steps=${steps} roads=${registry.counts().total}`];
  }

  function available() {
    depth = stack.length;
    return depth;
  }

  return { remember, discard, rollback, available, stack };
}

module.exports = { createJournal, MAX_HISTORY };
