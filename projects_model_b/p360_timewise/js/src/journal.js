"use strict";

const { CommandError } = require("./lexer");

function createJournal() {
  const entries = [];

  function record(snapshot, label) {
    entries.push({ label, snapshot });
  }

  function size() {
    return entries.length;
  }

  function labels() {
    return entries.map((entry) => entry.label);
  }

  function rollback(amount, registry) {
    if (!Number.isInteger(amount) || amount < 1 || amount > entries.length) {
      throw new CommandError("RANGE");
    }
    const start = entries.length - amount;
    const snapshot = entries[start].snapshot;
    entries.splice(start);
    registry.restore(snapshot);
    return { undone: amount, remaining: entries.length };
  }

  return { record, size, labels, rollback };
}

module.exports = { createJournal };
