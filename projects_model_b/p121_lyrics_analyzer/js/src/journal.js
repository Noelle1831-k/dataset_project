'use strict';

const JOURNAL_LIMIT = 64;

function createJournal(limit) {
  const bound = limit === undefined ? JOURNAL_LIMIT : limit;
  const snapshots = [];

  function record(registry) {
    if (snapshots.length >= bound) {
      snapshots.shift();
    }
    snapshots.push(registry.snapshot());
  }

  function depth() {
    return snapshots.length;
  }

  function rollback(steps) {
    if (steps <= 0 || steps > snapshots.length) {
      return null;
    }
    let state = null;
    for (let index = 0; index < steps; index += 1) {
      state = snapshots.pop();
    }
    return state;
  }

  return { record, depth, rollback };
}

module.exports = { JOURNAL_LIMIT, createJournal };
