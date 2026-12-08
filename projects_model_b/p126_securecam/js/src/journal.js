"use strict";

const HISTORY_LIMIT = 200;

function createJournal() {
  const journal = { entries: [] };

  journal.record = (action, snapshot) => {
    journal.entries.push({ action, state: snapshot });
    if (journal.entries.length > HISTORY_LIMIT) {
      journal.entries.shift();
    }
  };

  journal.depth = () => journal.entries.length;
  journal.canRollback = (steps) => steps >= 1 && steps <= journal.entries.length;

  journal.rollback = (registry, steps) => {
    let applied = 0;
    while (applied < steps && journal.entries.length > 0) {
      const entry = journal.entries.pop();
      registry.restore(entry.state);
      applied += 1;
    }
    return applied;
  };

  journal.lastAction = () => {
    if (journal.entries.length === 0) {
      return null;
    }
    return journal.entries[journal.entries.length - 1].action;
  };

  return journal;
}

module.exports = { createJournal, HISTORY_LIMIT };
