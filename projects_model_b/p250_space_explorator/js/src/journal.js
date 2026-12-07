"use strict";

const ADD = "ADD";
const MODIFY = "MODIFY";
const DELETE = "DELETE";

function createJournal() {
  const entries = [];

  function record(action, bodyId, before, after) {
    entries.push({ action: action, bodyId: bodyId, before: before, after: after });
  }

  function revisions() {
    return entries.length;
  }

  function revisionsFor(bodyId) {
    let total = 0;
    for (let i = 0; i < entries.length; i += 1) {
      if (entries[i].bodyId === bodyId) {
        total += 1;
      }
    }
    return total;
  }

  function rollback(registry, steps) {
    if (entries.length === 0) {
      return null;
    }
    let undone = 0;
    while (undone < steps && entries.length > 0) {
      const entry = entries.pop();
      if (entry.before === null) {
        registry.remove(entry.bodyId);
      } else {
        registry.replace(entry.before);
      }
      undone += 1;
    }
    return entries.length;
  }

  return { record, revisions, revisionsFor, rollback };
}

module.exports = { ADD, MODIFY, DELETE, createJournal };
