"use strict";

function createJournal() {
  const history = [];
  const limit = 50;

  function capture(snapshot) {
    history.push(snapshot);
    if (history.length > limit) history.shift();
  }

  function canRollback(steps) {
    return steps >= 1 && steps <= history.length;
  }

  function rollback(registry, steps) {
    if (history.length === 0) return false;
    if (!canRollback(steps)) return false;
    const target = history[history.length - steps];
    registry.restore(target);
    history.splice(history.length - steps, steps);
    return true;
  }

  return { capture, rollback, canRollback, depth: () => history.length };
}

module.exports = { createJournal };
