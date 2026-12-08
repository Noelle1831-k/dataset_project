"use strict";

const { MAX_HISTORY } = require("./domain");
const { LexError } = require("./lexer");

function createJournal(capacity) {
  const limit = capacity === undefined ? MAX_HISTORY : capacity;
  const entries = [];

  function record(kind, snapshot) {
    entries.push({ kind, snapshot });
    if (entries.length > limit) {
      entries.shift();
    }
  }

  function depth() {
    return entries.length;
  }

  function lastKind() {
    if (entries.length === 0) {
      return "NONE";
    }
    return entries[entries.length - 1].kind;
  }

  function rollback(steps) {
    if (entries.length === 0) {
      throw new LexError("NOTHING");
    }
    let actual = steps;
    if (actual > entries.length) {
      actual = entries.length;
    }
    let snapshot = null;
    for (let index = 0; index < actual; index += 1) {
      snapshot = entries.pop().snapshot;
    }
    return { steps: actual, snapshot };
  }

  function kinds() {
    return entries.map((entry) => entry.kind);
  }

  return { record, depth, lastKind, rollback, kinds };
}

module.exports = { createJournal };
