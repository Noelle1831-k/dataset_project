"use strict";

const HISTORY_LIMIT = 64;

function createJournal() {
  const history = [];

  function record(registry) {
    history.push(registry.snapshot());
    if (history.length > HISTORY_LIMIT) {
      history.shift();
    }
  }

  function rollback(registry) {
    if (history.length === 0) {
      return null;
    }
    const snap = history.pop();
    registry.restore(snap);
    return history.length;
  }

  function depth() {
    return history.length;
  }

  function clear() {
    history.length = 0;
  }

  return { record, rollback, depth, clear };
}

module.exports = { createJournal, HISTORY_LIMIT };
