"use strict";

// Pre-mutation snapshot journal with deterministic rewind semantics.
function createJournal() {
  const frames = [];

  function clear() {
    frames.length = 0;
  }

  function depth() {
    return frames.length;
  }

  function push(snapshot) {
    frames.push(snapshot);
  }

  function undo(amount) {
    if (amount < 1) {
      return { snapshot: null, error: "BAD_ARG" };
    }
    if (frames.length === 0) {
      return { snapshot: null, error: "NO_HISTORY" };
    }
    if (amount > frames.length) {
      return { snapshot: null, error: "ROLLBACK_RANGE" };
    }
    let restored = null;
    for (let index = 0; index < amount; index += 1) {
      restored = frames.pop();
    }
    return { snapshot: restored, error: null };
  }

  return { clear, depth, push, undo };
}

module.exports = { createJournal };
