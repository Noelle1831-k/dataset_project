"use strict";

function createJournal() {
  const records = [];

  function record(kind, before, after) {
    records.push({ kind, before, after });
  }

  function empty() {
    return records.length === 0;
  }

  function depth() {
    return records.length;
  }

  function undo(repository, steps) {
    const reverted = [];
    let remaining = steps;
    while (remaining > 0 && records.length > 0) {
      const record = records.pop();
      if (record.before === null) {
        repository.remove(record.after.id);
        reverted.push(record.after.id);
      } else {
        repository.replace(record.before);
        reverted.push(record.before.id);
      }
      remaining -= 1;
    }
    return reverted;
  }

  return { record, empty, depth, undo };
}

module.exports = { createJournal };
