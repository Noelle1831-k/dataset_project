"use strict";

const MAX_DEPTH = 4096;

// Append-only stack of inverse-capable mutations.
function createJournal() {
  const entries = [];

  function record(kind, sid, snapshot) {
    entries.push({ kind, sid, snapshot });
    if (entries.length > MAX_DEPTH) {
      entries.shift();
    }
  }

  return {
    record,
    depth() {
      return entries.length;
    },
    isEmpty() {
      return entries.length === 0;
    },
    popLast() {
      if (entries.length === 0) {
        return null;
      }
      return entries.pop();
    },
    kinds() {
      const tally = { reg: 0, upd: 0, rm: 0 };
      for (let index = 0; index < entries.length; index += 1) {
        const kind = entries[index].kind;
        if (Object.prototype.hasOwnProperty.call(tally, kind)) {
          tally[kind] += 1;
        }
      }
      return tally;
    },
    latestId() {
      if (entries.length === 0) {
        return null;
      }
      return entries[entries.length - 1].sid;
    },
  };
}

module.exports = { createJournal, MAX_DEPTH };
