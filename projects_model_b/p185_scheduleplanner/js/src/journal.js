"use strict";

const { ProtocolError } = require("./lexer");

function createJournal() {
  let entries = [];

  function record(snapshot) {
    entries.push(snapshot);
  }

  function depth() {
    return entries.length;
  }

  function rewind(steps) {
    if (steps < 1 || steps > 100) {
      throw new ProtocolError("DOMAIN");
    }
    if (steps > entries.length) {
      throw new ProtocolError("ROLLBACK_DEPTH");
    }
    const split = entries.length - steps;
    const target = entries[split];
    entries = entries.slice(0, split);
    return target;
  }

  return { record, depth, rewind };
}

module.exports = { createJournal };
