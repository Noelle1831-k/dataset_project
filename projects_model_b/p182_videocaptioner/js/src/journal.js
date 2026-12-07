"use strict";

const { InputError } = require("./lexer");

function createJournal() {
  const entries = [];

  function record(kind, trackId, cue = null, previous = null) {
    entries.push({ kind, trackId, cue, previous });
  }

  function size() {
    return entries.length;
  }

  function rewind(steps) {
    if (entries.length === 0) {
      throw new InputError("EMPTY");
    }
    if (steps < 1 || steps > entries.length) {
      throw new InputError("RANGE");
    }
    const cut = entries.length - steps;
    const detached = entries.slice(cut);
    entries.length = cut;
    detached.reverse();
    return detached;
  }

  return { record, size, rewind };
}

module.exports = { createJournal };
