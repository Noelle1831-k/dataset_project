"use strict";

function createJournal() {
  const records = [];

  function push(snapshot) {
    records.push(snapshot);
  }

  function depth() {
    return records.length;
  }

  function rollback(steps) {
    const applied = Math.min(steps, records.length);
    if (applied === 0) {
      return { applied: 0, restored: null };
    }
    let restored = null;
    for (let index = 0; index < applied; index += 1) {
      restored = records.pop();
    }
    return { applied, restored };
  }

  function clear() {
    records.length = 0;
  }

  return { push, depth, rollback, clear };
}

module.exports = { createJournal };
