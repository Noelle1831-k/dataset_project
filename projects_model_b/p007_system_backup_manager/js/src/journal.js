"use strict";

const { LexError } = require("./lexer");

function createJournal() {
  const entries = [];

  function push(op, snapshot) {
    entries.push({ op, snapshot });
  }

  function depth() {
    return entries.length;
  }

  function peek(back) {
    const index = entries.length - 1 - back;
    if (index < 0) {
      return undefined;
    }
    return entries[index];
  }

  function rollback(registry, steps) {
    if (steps < 1 || steps > entries.length) {
      throw new LexError("NO_HISTORY");
    }
    const index = entries.length - steps;
    registry.load(entries[index].snapshot);
    entries.length = index;
    return index;
  }

  function recent(limit) {
    const names = [];
    let cursor = 0;
    while (cursor < limit && cursor < entries.length) {
      names.push(entries[entries.length - 1 - cursor].op);
      cursor += 1;
    }
    return names;
  }

  return { push, depth, peek, rollback, recent };
}

module.exports = { createJournal };
