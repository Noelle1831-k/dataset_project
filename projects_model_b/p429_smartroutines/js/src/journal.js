"use strict";

const MAX_DEPTH = 50;

function createJournal(registry) {
  const history = [];

  function depth() {
    return history.length;
  }

  function record() {
    history.push(registry.snapshot());
    if (history.length > MAX_DEPTH) history.shift();
  }

  function canUndo(steps) {
    return steps >= 1 && steps <= history.length;
  }

  function undo(steps) {
    const target = history[history.length - steps];
    history.splice(history.length - steps, steps);
    registry.restore(target);
    return history.length;
  }

  return { record, depth, canUndo, undo };
}

module.exports = { createJournal, MAX_DEPTH };
