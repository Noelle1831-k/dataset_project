"use strict";

function createJournal(cap = 64) {
  let entries = [];

  function capture(registry, label) {
    entries.push({ label, state: registry.exportState() });
    if (entries.length > cap) {
      entries.shift();
    }
  }

  function count() {
    return entries.length;
  }

  function latestLabel() {
    return entries.length === 0 ? "-" : entries[entries.length - 1].label;
  }

  function replay(steps) {
    if (steps < 1 || steps > entries.length) {
      return null;
    }
    const index = entries.length - steps;
    const snapshot = entries[index].state;
    entries = entries.slice(0, index);
    return snapshot;
  }

  function clear() {
    entries = [];
  }

  return { capture, count, latestLabel, replay, clear };
}

module.exports = { createJournal };
