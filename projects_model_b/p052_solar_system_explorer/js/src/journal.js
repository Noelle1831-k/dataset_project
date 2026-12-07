'use strict';

function createJournal() {
  const history = [];

  function record(snapshot) {
    history.push(snapshot);
  }

  function depth() {
    return history.length;
  }

  function canRollback(steps) {
    return steps <= history.length;
  }

  function rollback(registry, steps) {
    if (!canRollback(steps)) return false;
    for (let index = 0; index < steps; index += 1) {
      registry.restore(history.pop());
    }
    return true;
  }

  return { record, depth, canRollback, rollback };
}

module.exports = { createJournal };
