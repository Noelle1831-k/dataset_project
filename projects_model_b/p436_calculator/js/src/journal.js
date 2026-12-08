"use strict";

const JOURNAL_CAPACITY = 64;

function createJournal(capacity) {
  const limit = capacity === undefined ? JOURNAL_CAPACITY : capacity;
  const entries = [];

  function record(rid, image) {
    entries.push({ rid, image });
    while (entries.length > limit) entries.shift();
    return entries.length;
  }

  function depth() {
    return entries.length;
  }

  function pop(count) {
    const taken = [];
    let remaining = count;
    while (remaining > 0 && entries.length > 0) {
      taken.push(entries.pop());
      remaining -= 1;
    }
    return taken;
  }

  function clear() {
    entries.length = 0;
    return 0;
  }

  function summary() {
    return entries.length === 0 ? "EMPTY" : "DEPTH=" + String(entries.length);
  }

  return { record, depth, pop, clear, summary };
}

module.exports = { JOURNAL_CAPACITY, createJournal };
