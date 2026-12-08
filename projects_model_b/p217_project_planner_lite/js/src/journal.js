"use strict";

const { MAX_JOURNAL } = require("./domain");

function createJournal() {
  const entries = [];

  function push(registry, tick) {
    entries.push({ tick, tasks: registry.snapshot() });
    while (entries.length > MAX_JOURNAL) {
      entries.shift();
    }
  }

  function size() {
    return entries.length;
  }

  function peekTick() {
    if (entries.length === 0) {
      return null;
    }
    return entries[entries.length - 1].tick;
  }

  function rollback(registry, count) {
    let restored = 0;
    let tick = null;
    while (restored < count && entries.length > 0) {
      const entry = entries.pop();
      registry.restore(entry.tasks);
      tick = entry.tick;
      restored += 1;
    }
    return { restored, tick };
  }

  return { push, size, peekTick, rollback };
}

module.exports = { createJournal };
