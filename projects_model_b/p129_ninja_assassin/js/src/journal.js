"use strict";

function createJournal(capacity = 1000) {
  let entries = [];

  function depth() {
    return entries.length;
  }

  function hasEntries() {
    return entries.length > 0;
  }

  function record(ident, op, before, after) {
    entries.push({ ident, op, before, after });
    if (entries.length > capacity) entries.shift();
  }

  function take(steps) {
    const batch = entries.slice(-steps);
    entries = entries.slice(0, entries.length - steps);
    return batch;
  }

  return { depth, hasEntries, record, take };
}

module.exports = { createJournal };
