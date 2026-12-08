"use strict";

const { cloneRecord } = require("./domain");
const { makeError } = require("./lexer");

function createJournal() {
  const entries = [];

  function capture(kind, ident, previous) {
    entries.push({ kind, ident, previous: cloneRecord(previous) });
  }

  function size() {
    return entries.length;
  }

  function rollback(registry, steps) {
    if (steps < 1 || steps > entries.length) throw makeError("EMPTY");
    let done = 0;
    while (done < steps) {
      const entry = entries.pop();
      if (entry.previous === null) {
        registry.erase(entry.ident);
      } else {
        registry.put(cloneRecord(entry.previous));
      }
      done += 1;
    }
    return done;
  }

  return { capture, size, rollback };
}

module.exports = { createJournal };
