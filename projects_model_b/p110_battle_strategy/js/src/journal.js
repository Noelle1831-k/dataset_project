'use strict';

const JOURNAL_CAPACITY = 64;

function createJournal(capacity) {
  const limit = capacity === undefined ? JOURNAL_CAPACITY : capacity;
  let entries = [];

  function clear() {
    entries = [];
  }

  function record(snapshot) {
    entries.push(snapshot);
    while (entries.length > limit) {
      entries.shift();
    }
  }

  function pop() {
    if (entries.length === 0) {
      return undefined;
    }
    return entries.pop();
  }

  function depth() {
    return entries.length;
  }

  function isEmpty() {
    return entries.length === 0;
  }

  function remaining() {
    return limit - entries.length;
  }

  function peekTicks() {
    return entries.map((snap) => snap.tick);
  }

  return { clear, record, pop, depth, isEmpty, remaining, peekTicks };
}

module.exports = { createJournal, JOURNAL_CAPACITY };
