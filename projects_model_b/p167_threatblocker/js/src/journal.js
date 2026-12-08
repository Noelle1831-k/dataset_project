"use strict";

const HISTORY_LIMIT = 64;

function createJournal(limit = HISTORY_LIMIT) {
  const entries = [];

  function record(rows) {
    entries.push(rows.slice());
    if (entries.length > limit) {
      entries.shift();
    }
  }

  function available() {
    return entries.length;
  }

  function rollback(steps) {
    if (steps < 1 || steps > entries.length) {
      return null;
    }
    const target = entries[entries.length - steps].slice();
    entries.length -= steps;
    return target;
  }

  function clear() {
    entries.length = 0;
  }

  return { record, available, rollback, clear };
}

module.exports = { HISTORY_LIMIT, createJournal };
