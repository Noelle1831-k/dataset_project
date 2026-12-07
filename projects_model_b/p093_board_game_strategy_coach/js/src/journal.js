"use strict";

const MAX_RECORDS = 1000;

function createJournal() {
  const records = [];

  function clear() {
    records.length = 0;
  }

  function log(kind, before, after) {
    if (records.length >= MAX_RECORDS) records.shift();
    records.push({ kind, before, after });
  }

  function depth() {
    return records.length;
  }

  function rollback(registry, steps) {
    let restored = 0;
    while (restored < steps && records.length > 0) {
      const record = records.pop();
      if (record.kind === "REGISTER") registry.remove(record.after.ident);
      else registry.put(record.before);
      restored += 1;
    }
    return restored;
  }

  return { clear, log, depth, rollback };
}

module.exports = { MAX_RECORDS, createJournal };
