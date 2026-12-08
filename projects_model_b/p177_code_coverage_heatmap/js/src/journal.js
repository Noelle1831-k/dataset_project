"use strict";

const MAX_HISTORY = 10000;

function createJournal() {
  const entries = [];

  function depth() {
    return entries.length;
  }

  function record(action, fileId, before) {
    if (entries.length >= MAX_HISTORY) return false;
    entries.push({ action, fileId, before });
    return true;
  }

  function undo(repository, count) {
    let reverted = 0;
    while (reverted < count && entries.length > 0) {
      const entry = entries.pop();
      if (entry.action === "REGISTER") {
        repository.remove(entry.fileId);
      } else {
        repository.update(entry.before);
      }
      reverted += 1;
    }
    return reverted;
  }

  function lastAction() {
    return entries.length === 0 ? null : entries[entries.length - 1].action;
  }

  function clear() {
    entries.length = 0;
  }

  return { depth, record, undo, lastAction, clear };
}

module.exports = { createJournal, MAX_HISTORY };
