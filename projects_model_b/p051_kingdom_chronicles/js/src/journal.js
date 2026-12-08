"use strict";

const MAX_ENTRIES = 2048;

class JournalError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

/** Bounded FIFO transaction history with reverse snapshot replay. */
function createJournal() {
  const entries = [];

  function capture(kid, before, kind, turn) {
    if (entries.length >= MAX_ENTRIES) {
      entries.shift();
    }
    entries.push({ kid, before, kind, turn });
  }

  function size() {
    return entries.length;
  }

  function peek() {
    return entries.length === 0 ? null : entries[entries.length - 1].kind;
  }

  function rollback(registry, steps) {
    if (steps <= 0) {
      throw new JournalError("RANGE");
    }
    if (entries.length === 0) {
      throw new JournalError("EMPTY");
    }
    const take = Math.min(steps, entries.length);
    let restored = 0;
    let turn = registry.turn;
    for (let index = 0; index < take; index += 1) {
      const entry = entries.pop();
      if (entry.kind === "FOUND") {
        registry.remove(entry.kid);
      } else {
        registry.restore(entry.kid, entry.before);
      }
      turn = entry.turn;
      restored += 1;
    }
    registry.turn = turn;
    return { restored, turn };
  }

  return { capture, size, peek, rollback };
}

module.exports = { MAX_ENTRIES, JournalError, createJournal };
