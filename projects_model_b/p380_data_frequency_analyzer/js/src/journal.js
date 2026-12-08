"use strict";

function createJournal() {
  const entries = [];
  const audit = [];

  function record(snapshot, op, dsId) {
    entries.push({ snapshot, op, ds: dsId });
    audit.push({ op, ds: dsId });
  }

  function depth() {
    return entries.length;
  }

  function lastOp() {
    if (audit.length === 0) {
      return "-";
    }
    return audit[audit.length - 1].op;
  }

  function undo(count, registry) {
    let done = 0;
    while (done < count && entries.length > 0) {
      const entry = entries.pop();
      registry.restore(entry.snapshot);
      done += 1;
    }
    return done;
  }

  return { record, depth, lastOp, undo };
}

module.exports = { createJournal };
