"use strict";

function createJournal() {
  const entries = [];

  function record(wid, before, action) {
    entries.push({ wid, before, action });
  }

  function remaining() {
    return entries.length;
  }

  function pop() {
    if (entries.length === 0) {
      throw new Error("empty journal");
    }
    return entries.pop();
  }

  function tail(limit) {
    if (limit <= 0) {
      return [];
    }
    const start = Math.max(0, entries.length - limit);
    return entries.slice(start);
  }

  function clear() {
    entries.length = 0;
  }

  return { record, remaining, pop, tail, clear };
}

module.exports = { createJournal };
