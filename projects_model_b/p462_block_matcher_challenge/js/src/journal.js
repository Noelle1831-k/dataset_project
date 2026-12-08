"use strict";

function createJournal() {
  const states = [];
  const entries = [];

  return {
    clear() {
      states.length = 0;
      entries.length = 0;
    },

    push(state, entry) {
      states.push(state);
      entries.push(entry);
    },

    canUndo() {
      return states.length > 0;
    },

    pop() {
      return { state: states.pop(), entry: entries.pop() };
    },

    count() {
      return entries.length;
    },

    last() {
      return entries.length > 0 ? entries[entries.length - 1] : null;
    },
  };
}

function buildEntry(turn, r1, c1, r2, c2, gain, combo, score) {
  return { turn, r1, c1, r2, c2, gain, combo, score };
}

function renderLast(entry) {
  if (entry === null) {
    return "-";
  }
  return "move=" + entry.turn + " at=" + entry.r1 + "," + entry.c1 +
    ">" + entry.r2 + "," + entry.c2 + " gain=" + entry.gain +
    " combo=" + entry.combo + " score=" + entry.score;
}

module.exports = { createJournal, buildEntry, renderLast };
