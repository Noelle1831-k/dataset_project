"use strict";

function createJournal(limit = 10000) {
  const entries = [];

  function record(kind, before, after) {
    entries.push({ kind, before, after });
    if (entries.length > limit) {
      entries.shift();
    }
  }

  function depth() {
    return entries.length;
  }

  function rollback(repository, steps) {
    if (entries.length === 0) {
      return { error: "EMPTY", applied: 0 };
    }
    if (steps < 1 || steps > entries.length) {
      return { error: "RANGE", applied: 0 };
    }
    for (let step = 0; step < steps; step += 1) {
      const entry = entries.pop();
      if (entry.kind === "REGISTER") {
        repository.discard(entry.after.ident);
      } else {
        repository.put(entry.before);
      }
    }
    return { error: null, applied: steps };
  }

  return { record, depth, rollback };
}

module.exports = { createJournal };
