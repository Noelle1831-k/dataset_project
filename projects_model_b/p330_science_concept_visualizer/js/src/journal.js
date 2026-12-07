"use strict";

function createJournal() {
  const entries = [];

  function record(kind, conceptId, before) {
    entries.push({ kind, conceptId, before });
  }

  function size() {
    return entries.length;
  }

  function isEmpty() {
    return entries.length === 0;
  }

  function popLast() {
    if (entries.length === 0) return null;
    return entries.pop();
  }

  function clear() {
    entries.length = 0;
  }

  function kinds() {
    return entries.map((entry) => entry.kind);
  }

  return { record, size, isEmpty, popLast, clear, kinds };
}

module.exports = { createJournal };
