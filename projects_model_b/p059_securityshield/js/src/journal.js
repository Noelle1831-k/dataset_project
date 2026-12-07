"use strict";

function createJournal() {
  const entries = [];

  function size() {
    return entries.length;
  }

  function record(op, id, previous) {
    entries.push({
      op,
      id,
      previous: previous === null || previous === undefined ? null : { ...previous },
    });
  }

  function pop() {
    return entries.length === 0 ? null : entries.pop();
  }

  function clear() {
    entries.length = 0;
  }

  return { size, record, pop, clear };
}

module.exports = { createJournal };
