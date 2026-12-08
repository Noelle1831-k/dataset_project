"use strict";

const { cloneThreat } = require("./domain");

function createJournal() {
  const entries = [];

  function push(operation, ident, before) {
    entries.push({
      operation,
      id: ident,
      before: before === null ? null : cloneThreat(before),
    });
  }

  function depth() {
    return entries.length;
  }

  function rollback(repo, requested) {
    const applied = Math.min(requested, entries.length);
    for (let i = 0; i < applied; i += 1) {
      const entry = entries.pop();
      if (entry.before === null) {
        repo.remove(entry.id);
      } else {
        repo.replace(cloneThreat(entry.before));
      }
    }
    return applied;
  }

  function operations() {
    return entries.map((entry) => entry.operation);
  }

  return { push, depth, rollback, operations };
}

module.exports = { createJournal };
