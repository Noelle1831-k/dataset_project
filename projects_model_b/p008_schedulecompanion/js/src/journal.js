"use strict";

const journalLimit = 32;

function createJournal() {
  const entries = [];

  function depth() {
    return entries.length;
  }

  function record(tasks, revision) {
    const copies = tasks.map((task) => ({ ...task }));
    entries.push({ tasks: copies, revision });
    while (entries.length > journalLimit) {
      entries.shift();
    }
  }

  function rollback(steps) {
    if (!Number.isInteger(steps) || steps < 1 || steps > entries.length) {
      return null;
    }
    const index = entries.length - steps;
    const target = entries[index];
    entries.splice(index, entries.length - index);
    return {
      tasks: target.tasks.map((task) => ({ ...task })),
      revision: target.revision,
    };
  }

  function replayed() {
    return entries.map((entry) => [entry.tasks.length, entry.revision]);
  }

  function clear() {
    entries.length = 0;
  }

  return { depth, record, rollback, replayed, clear, limit: journalLimit };
}

module.exports = { createJournal };
