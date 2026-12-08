"use strict";

function createJournal() {
  const entries = [];

  function record(kind, cardId, card = null) {
    entries.push({ kind, cardId, card });
  }

  function depth() {
    return entries.length;
  }

  function replay(steps) {
    const popped = [];
    for (let index = 0; index < steps; index += 1) {
      popped.push(entries.pop());
    }
    return popped;
  }

  function clear() {
    entries.length = 0;
  }

  return { record, depth, replay, clear };
}

module.exports = { createJournal };
