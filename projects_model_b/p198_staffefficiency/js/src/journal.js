"use strict";

function createJournal(limit = 200) {
  const entries = [];

  function record(snapshot) {
    entries.push(snapshot);
    if (entries.length > limit) {
      entries.shift();
    }
  }

  function depth() {
    return entries.length;
  }

  function restore(registry, steps) {
    const actual = Math.min(steps, entries.length);
    for (let index = 0; index < actual; index += 1) {
      registry.restore(entries.pop());
    }
    return actual;
  }

  return { record, depth, restore };
}

module.exports = { createJournal };
