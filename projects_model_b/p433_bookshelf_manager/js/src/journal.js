"use strict";

function createJournal(capacity = 1000) {
  const entries = [];

  function record(bookId, previous) {
    entries.push({ bookId, previous });
    if (entries.length > capacity) entries.shift();
  }

  function depth() {
    return entries.length;
  }

  function clear() {
    entries.length = 0;
  }

  function rollback(steps, restore) {
    let applied = 0;
    while (applied < steps && entries.length > 0) {
      const entry = entries.pop();
      restore(entry.bookId, entry.previous);
      applied += 1;
    }
    return applied;
  }

  function recent(limit = 5) {
    if (limit <= 0) return [];
    return entries.slice(Math.max(0, entries.length - limit)).reverse();
  }

  function describe() {
    return "history=" + entries.length;
  }

  return { record, depth, clear, rollback, recent, describe };
}

module.exports = { createJournal };
