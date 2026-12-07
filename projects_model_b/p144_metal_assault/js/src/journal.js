"use strict";

function createJournal() {
  const records = [];

  function clear() {
    records.length = 0;
  }

  function record(registry) {
    records.push(registry.snapshot());
  }

  function remaining() {
    return records.length;
  }

  function undo(registry, steps) {
    const actual = Math.min(steps, records.length);
    for (let index = 0; index < actual; index += 1) {
      const snap = records.pop();
      registry.restore(snap);
    }
    return actual;
  }

  return { clear, record, remaining, undo };
}

module.exports = { createJournal };
