"use strict";

function createJournal(limit = 128) {
  const entries = [];
  let replayed = 0;

  function record(kind, id, state) {
    const entry = { kind, id, state };
    entries.push(entry);
    if (entries.length > limit) entries.shift();
    return entry;
  }

  function pop() {
    if (entries.length === 0) return null;
    return entries.pop();
  }

  function depth() {
    return entries.length;
  }

  function clear() {
    entries.length = 0;
  }

  function describeTop() {
    return entries.length === 0 ? "NONE" : entries[entries.length - 1].kind;
  }

  function countReplay() {
    replayed += 1;
    return replayed;
  }

  return { record, pop, depth, clear, describeTop, countReplay };
}

module.exports = { createJournal };
