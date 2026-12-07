"use strict";

const { ProtocolError } = require("./lexer");
const { cloneSong } = require("./domain");

function createJournal(limit = 64) {
  const entries = [];

  function record(before, sid) {
    entries.push({ before: before === null ? null : cloneSong(before), sid });
    if (entries.length > limit) {
      entries.shift();
    }
  }

  function size() {
    return entries.length;
  }

  function rollback(registry, steps) {
    if (steps > entries.length) {
      throw new ProtocolError("EMPTY");
    }
    let restored = 0;
    while (restored < steps) {
      const entry = entries.pop();
      if (entry.before === null) {
        registry.remove(entry.sid);
      } else {
        registry.put(cloneSong(entry.before));
      }
      restored += 1;
    }
    return { restored, remaining: entries.length };
  }

  return { record, size, rollback };
}

module.exports = { createJournal };
