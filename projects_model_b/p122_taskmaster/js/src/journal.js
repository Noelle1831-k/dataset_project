"use strict";

const { LexError } = require("./lexer");

function createJournal(initialSnapshot) {
  let snapshots = [initialSnapshot];
  let events = [];

  return {
    revision() {
      return snapshots.length - 1;
    },
    record(snapshot, event) {
      snapshots.push(snapshot);
      events.push(event);
      return snapshots.length - 1;
    },
    rollback(steps) {
      const depth = snapshots.length - 1;
      if (depth === 0) throw new LexError("EMPTY");
      if (steps > depth) throw new LexError("RANGE");
      const target = depth - steps;
      const snapshot = snapshots[target];
      snapshots = snapshots.slice(0, target + 1);
      events = events.slice(0, target);
      return { snapshot, revision: target };
    },
  };
}

module.exports = { createJournal };
