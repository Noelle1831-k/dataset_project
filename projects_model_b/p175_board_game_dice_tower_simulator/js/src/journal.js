"use strict";

function createJournal() {
  let entries = [];

  function clear() {
    entries = [];
  }

  function record(roll) {
    entries.push({ ...roll, dice: roll.dice.slice() });
  }

  function undo() {
    if (entries.length === 0) {
      return null;
    }
    return entries.pop();
  }

  function depth() {
    return entries.length;
  }

  function last() {
    return entries.length > 0 ? entries[entries.length - 1] : null;
  }

  function replay(registry) {
    const config = registry.getConfig();
    registry.reset(config);
    for (const entry of entries) {
      registry.addRoll({ ...entry, dice: entry.dice.slice() });
    }
  }

  return { clear, record, undo, depth, last, replay };
}

module.exports = { createJournal };
