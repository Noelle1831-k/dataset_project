"use strict";

function createJournal() {
  const entries = [];

  function record(action, entity, before) {
    entries.push({ action, ident: entity.ident, before });
  }

  function rollback(registry, amount) {
    let applied = 0;
    while (applied < amount && entries.length > 0) {
      const entry = entries.pop();
      if (entry.action === "create") {
        registry.drop(entry.ident);
      } else {
        registry.restore(entry.before);
      }
      applied += 1;
    }
    return applied;
  }

  function remaining() {
    return entries.length;
  }

  function lastAction() {
    return entries.length === 0 ? "EMPTY" : entries[entries.length - 1].action;
  }

  return { record, rollback, remaining, lastAction };
}

module.exports = { createJournal };
