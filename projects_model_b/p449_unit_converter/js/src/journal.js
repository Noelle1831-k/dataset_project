"use strict";

const { ProtocolError } = require("./lexer");
const { MAX_JOURNAL } = require("./domain");

function createJournal() {
  let entries = [];
  let seq = 0;

  return {
    capture(repository, operation) {
      const snapshot = repository.snapshot();
      seq += 1;
      entries.push({ seq, operation, snapshot });
      if (entries.length > MAX_JOURNAL) {
        entries.shift();
      }
    },
    rollback(repository, steps) {
      if (!Number.isInteger(steps) || steps < 1 || steps > entries.length) {
        throw new ProtocolError("NO_HISTORY");
      }
      const index = entries.length - steps;
      repository.restore(entries[index].snapshot);
      entries.splice(index, steps);
      return { steps, seq, records: repository.count() };
    },
    depth() {
      return entries.length;
    },
  };
}

module.exports = { createJournal };
