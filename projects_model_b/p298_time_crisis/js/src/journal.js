"use strict";

const MAX_JOURNAL = 1024;

class JournalError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function createJournal(limit = MAX_JOURNAL) {
  const entries = [];

  function depth() {
    return entries.length;
  }

  function capture(snapshot) {
    if (entries.length >= limit) return false;
    entries.push(snapshot);
    return true;
  }

  function rollback(registry, steps) {
    if (steps <= 0 || steps > entries.length) throw new JournalError("EMPTY_JOURNAL");
    const index = entries.length - steps;
    const restored = entries[index];
    entries.splice(index, entries.length - index);
    registry.restore(restored);
    return { steps, depth: entries.length };
  }

  function lastSnapshot() {
    return entries.length ? entries[entries.length - 1] : null;
  }

  return { depth, capture, rollback, lastSnapshot };
}

module.exports = { createJournal, JournalError, MAX_JOURNAL };
