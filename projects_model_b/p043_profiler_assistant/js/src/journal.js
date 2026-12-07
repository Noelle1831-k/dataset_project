"use strict";

function createJournal() {
  const entries = [];

  function remaining() {
    return entries.length;
  }

  function recordRegister(id) {
    entries.push({ operation: "REGISTER", id, before: null });
  }

  function recordUpdate(before) {
    entries.push({ operation: "UPDATE", id: before.id, before });
  }

  function recordRemove(before) {
    entries.push({ operation: "REMOVE", id: before.id, before });
  }

  function undo(repository, steps) {
    let undone = 0;
    while (undone < steps && entries.length > 0) {
      const entry = entries.pop();
      if (entry.operation === "REGISTER") {
        repository.forceRemove(entry.id);
      } else {
        repository.forceInsert(entry.before);
      }
      undone += 1;
    }
    return undone;
  }

  return { remaining, recordRegister, recordUpdate, recordRemove, undo };
}

module.exports = { createJournal };
