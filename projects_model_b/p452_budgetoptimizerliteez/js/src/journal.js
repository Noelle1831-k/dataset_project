"use strict";

class JournalError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function createJournal() {
  const entries = [];

  function record(kind, ident, value = 0, snapshot = null) {
    entries.push({ kind, ident, value, snapshot });
  }

  function remaining() {
    return entries.length;
  }

  function rollback(repo, count) {
    if (count <= 0) {
      throw new JournalError("ARG");
    }
    if (entries.length === 0) {
      throw new JournalError("EMPTY");
    }
    if (count > entries.length) {
      throw new JournalError("RANGE");
    }
    for (let step = 0; step < count; step += 1) {
      const patch = entries.pop();
      const budget = repo.get(patch.ident);
      if (patch.kind === "CREATE") {
        repo.erase(patch.ident);
      } else if (patch.kind === "SPEND" && budget !== null) {
        budget.spent = Math.max(0, budget.spent - patch.value);
      } else if (patch.kind === "UPDATE" && budget !== null) {
        budget.limit = patch.value;
      } else if (patch.kind === "REMOVE" && patch.snapshot !== null) {
        repo.restore(patch.snapshot);
      }
    }
    return count;
  }

  return { record, remaining, rollback };
}

module.exports = { JournalError, createJournal };
