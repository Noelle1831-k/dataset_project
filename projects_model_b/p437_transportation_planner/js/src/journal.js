"use strict";

function createJournal() {
  const entries = [];

  function depth() {
    return entries.length;
  }

  function record(label, state, keep = 512) {
    entries.push({ label, state });
    if (entries.length > keep) {
      entries.shift();
    }
  }

  function peekState() {
    if (entries.length === 0) {
      return undefined;
    }
    return entries[entries.length - 1].state;
  }

  function undo(n) {
    const size = entries.length;
    if (size === 0) {
      return { state: undefined, err: "EMPTY", actual: 0 };
    }
    if (n < 1 || n > 1000) {
      return { state: undefined, err: "BAD_VALUE", actual: 0 };
    }
    if (n > size) {
      return { state: undefined, err: "BAD_ARG", actual: 0 };
    }
    const index = size - n;
    const state = entries[index].state;
    entries.length = index;
    return { state, err: null, actual: n };
  }

  function labels() {
    return entries
      .slice()
      .reverse()
      .map((entry) => entry.label);
  }

  return { depth, record, peekState, undo, labels };
}

module.exports = { createJournal };
