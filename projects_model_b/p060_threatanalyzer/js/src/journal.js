"use strict";
const { fail } = require("./lexer");

function createJournal() {
  const entries = [];
  return {
    record(kind, before, after) {
      if (!["add", "update", "remove"].includes(kind)) fail("syntax");
      entries.push({ kind, before, after });
    },
    rewind(steps) {
      const undone = [];
      for (let index = 0; index < steps; index += 1) undone.push(entries.pop());
      return undone;
    },
    pop() {
      return entries.pop();
    },
    count() {
      return entries.length;
    }
  };
}

module.exports = { createJournal };
