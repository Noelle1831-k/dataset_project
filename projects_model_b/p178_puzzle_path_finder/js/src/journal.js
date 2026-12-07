"use strict";

const MAX_DEPTH = 64;

function createJournal(capacity = MAX_DEPTH) {
  let entries = [];

  function clear() {
    entries = [];
  }

  function push(snapshot) {
    if (entries.length >= capacity) {
      entries.shift();
    }
    entries.push(snapshot);
  }

  function pop() {
    if (entries.length === 0) {
      return null;
    }
    return entries.pop();
  }

  function depth() {
    return entries.length;
  }

  function replay(steps) {
    let restored = null;
    let taken = 0;
    while (taken < steps && entries.length > 0) {
      restored = entries.pop();
      taken += 1;
    }
    return { taken, restored };
  }

  return { clear, push, pop, depth, replay };
}

module.exports = { createJournal, MAX_DEPTH };
