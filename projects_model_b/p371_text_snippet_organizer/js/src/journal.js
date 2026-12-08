// Bounded inverse-operation journal for atomic rollback.
"use strict";

const { CommandError } = require("./lexer");

const JOURNAL_LIMIT = 256;

function createJournal(limit = JOURNAL_LIMIT) {
  const entries = [];

  function record(kind, snapshot) {
    entries.push({ kind, old: snapshot === null ? null : snapshot });
    if (entries.length > limit) {
      entries.shift();
    }
  }

  function size() {
    return entries.length;
  }

  function canRollback(steps) {
    return steps >= 1 && steps <= entries.length;
  }

  function rollback(registry, steps) {
    if (!canRollback(steps)) {
      throw new CommandError("EMPTY");
    }
    const batch = entries.slice(entries.length - steps);
    entries.length -= steps;
    for (let index = batch.length - 1; index >= 0; index -= 1) {
      const entry = batch[index];
      if (entry.kind === "REGISTER") {
        registry.remove(entry.old.id);
      } else if (entry.kind === "UPDATE") {
        registry.replace(entry.old);
      } else if (entry.kind === "REMOVE") {
        registry.restore(entry.old);
      }
    }
    return batch.length;
  }

  return { record, size, canRollback, rollback };
}

module.exports = { createJournal, JOURNAL_LIMIT };
