"use strict";

const { LexError } = require("./lexer");

function createJournal() {
  const history = new Map();

  function push(uid, snapshot) {
    if (!history.has(uid)) history.set(uid, []);
    history.get(uid).push(snapshot);
  }

  function depth(uid) {
    return history.has(uid) ? history.get(uid).length : 0;
  }

  function rollback(uid, steps) {
    const entries = history.get(uid) || [];
    if (entries.length === 0) throw new LexError("EMPTY");
    if (steps > entries.length) throw new LexError("RANGE");
    const at = entries.length - steps;
    const snapshot = entries[at];
    entries.splice(at, steps);
    return { snapshot, remaining: entries.length };
  }

  return { push, depth, rollback };
}

module.exports = { createJournal };
