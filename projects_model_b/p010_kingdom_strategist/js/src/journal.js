"use strict";

function createJournal() {
  const entries = [];

  function isAvailable(steps) {
    return steps > 0 && steps <= entries.length;
  }

  function record(action, state) {
    const entry = { action, state };
    entries.push(entry);
  }

  function count() {
    return entries.length;
  }

  function undo(steps) {
    if (!isAvailable(steps)) {
      return null;
    }
    const mark = entries.length - steps;
    const state = entries[mark].state;
    entries.splice(mark);
    return state;
  }

  return {
    record,
    count,
    undo,
  };
}

module.exports = { createJournal };
