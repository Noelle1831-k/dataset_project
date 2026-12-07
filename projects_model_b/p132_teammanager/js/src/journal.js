"use strict";

const { cloneState } = require("./domain");
const { ProtocolError } = require("./lexer");

function createJournal() {
  const entries = [];

  function clear() {
    entries.length = 0;
  }

  function length() {
    return entries.length;
  }

  function record(label, state) {
    entries.push({ label, state: cloneState(state) });
  }

  function rewind(steps) {
    if (steps <= 0 || steps > entries.length) {
      throw new ProtocolError("NO_HISTORY");
    }
    const target = entries.length - steps;
    const restored = cloneState(entries[target].state);
    entries.splice(target, entries.length - target);
    return restored;
  }

  function lastLabel() {
    return entries.length ? entries[entries.length - 1].label : "";
  }

  return { clear, length, record, rewind, lastLabel };
}

module.exports = { createJournal };
