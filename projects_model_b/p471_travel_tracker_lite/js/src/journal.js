"use strict";

const { AppError } = require("./domain");

const JOURNAL_LIMIT = 64;

function createJournal(limit = JOURNAL_LIMIT) {
  const entries = [];

  function record(tripId, before) {
    if (entries.length >= limit) {
      entries.shift();
    }
    entries.push({ tripId, before });
  }

  function size() {
    return entries.length;
  }

  function rollback(count, registry) {
    if (count <= 0) {
      throw new AppError("RANGE");
    }
    if (count > entries.length) {
      throw new AppError("EMPTY");
    }
    let restored = 0;
    while (restored < count) {
      const entry = entries.pop();
      if (entry.before === null) {
        registry.remove(entry.tripId);
      } else {
        registry.put(entry.before);
      }
      restored += 1;
    }
    return restored;
  }

  return { record, size, rollback };
}

module.exports = { createJournal, JOURNAL_LIMIT };
