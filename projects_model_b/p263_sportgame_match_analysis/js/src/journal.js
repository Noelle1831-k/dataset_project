"use strict";

const JOURNAL_CAPACITY = 128;

function createJournal() {
  const entries = [];
  let rollbackOps = 0;

  function push(snapshot) {
    entries.push(snapshot);
    if (entries.length > JOURNAL_CAPACITY) {
      entries.shift();
    }
  }

  function size() {
    return entries.length;
  }

  function clear() {
    entries.length = 0;
  }

  function rollback(reg, n) {
    if (entries.length === 0) {
      return "EMPTY_JOURNAL";
    }
    if (n < 1 || n > entries.length) {
      return "RANGE";
    }
    for (let step = 0; step < n; step += 1) {
      const snapshot = entries.pop();
      reg.restore(snapshot);
    }
    rollbackOps += n;
    return null;
  }

  return { push, size, clear, rollback, stats: () => ({ rollbackOps }) };
}

module.exports = { JOURNAL_CAPACITY, createJournal };
