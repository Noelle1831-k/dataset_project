"use strict";

const JOURNAL_LIMIT = 64;

function createJournal() {
  // Bounded newest-last list of inverse operations.
  const records = [];
  let seq = 0;

  return {
    record(kind, before, after) {
      seq += 1;
      records.push({ kind, before, after });
      if (records.length > JOURNAL_LIMIT) {
        records.shift();
      }
      return seq;
    },
    depth() {
      return records.length;
    },
    isEmpty() {
      return records.length === 0;
    },
    peek() {
      if (records.length === 0) {
        return "-";
      }
      return records[records.length - 1].kind;
    },
    undo(registry, steps) {
      let done = 0;
      let last = "-";
      while (done < steps && records.length > 0) {
        const entry = records.pop();
        if (entry.kind === "REGISTER") {
          registry.discard(entry.after.ident);
        } else if (entry.kind === "UPDATE") {
          registry.replace(entry.before);
        } else if (entry.kind === "REMOVE") {
          registry.restore(entry.before);
        }
        done += 1;
        last = entry.kind;
      }
      return { done, last };
    },
  };
}

module.exports = { createJournal, JOURNAL_LIMIT };
