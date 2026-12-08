"use strict";

function createJournal() {
  const entries = [];

  function record(op, ident, before) {
    entries.push({ op, ident, before });
    return entries.length;
  }

  function size() {
    return entries.length;
  }

  function take(count) {
    if (count <= 0 || count > entries.length) {
      return null;
    }
    const batch = entries.slice(entries.length - count);
    entries.splice(entries.length - count, count);
    return batch;
  }

  function ops() {
    return entries.map((entry) => entry.op);
  }

  function clear() {
    entries.length = 0;
  }

  return { record, size, take, ops, clear };
}

module.exports = { createJournal };
