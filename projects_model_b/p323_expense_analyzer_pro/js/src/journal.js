"use strict";
// Bounded transaction journal of full state snapshots.
const domain = require("./domain");

function createJournal() {
  const entries = [];
  let dropped = 0;

  function push(verb, snapshot) {
    entries.push({ verb, state: snapshot });
    while (entries.length > domain.MAX_JOURNAL) {
      entries.shift();
      dropped += 1;
    }
  }

  function pop() {
    entries.pop();
  }

  function size() {
    return entries.length;
  }

  function lastVerb() {
    if (entries.length === 0) return undefined;
    return entries[entries.length - 1].verb;
  }

  function rollback(n) {
    if (n < 1 || n > entries.length) return undefined;
    const index = entries.length - n;
    const state = entries[index].state;
    entries.splice(index, entries.length - index);
    return state;
  }

  function clear() {
    entries.length = 0;
    dropped = 0;
  }

  return { push, pop, size, lastVerb, rollback, clear, dropped: () => dropped };
}

module.exports = { createJournal };
