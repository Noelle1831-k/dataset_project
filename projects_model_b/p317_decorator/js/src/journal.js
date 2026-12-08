"use strict";

const { ProtocolError } = require("./lexer");
const { JOURNAL_DEPTH, snapshotPanel } = require("./domain");

function createJournal(depth = JOURNAL_DEPTH) {
  const stacks = new Map();

  function stackFor(name) {
    let stack = stacks.get(name);
    if (stack === undefined) {
      stack = [];
      stacks.set(name, stack);
    }
    return stack;
  }

  function record(panel) {
    const stack = stackFor(panel.name);
    stack.push(snapshotPanel(panel));
    if (stack.length > depth) {
      stack.shift();
    }
  }

  function levels(name) {
    const stack = stacks.get(name);
    return stack === undefined ? 0 : stack.length;
  }

  function rollback(panel, steps) {
    const available = levels(panel.name);
    if (steps < 1 || steps > available) {
      throw new ProtocolError("NO_HISTORY");
    }
    const stack = stackFor(panel.name);
    let restored = null;
    for (let count = 0; count < steps; count += 1) {
      restored = stack.pop();
    }
    panel.nextSlot = restored.nextSlot;
    panel.placements = restored.placements.slice();
    return steps;
  }

  return { record, levels, rollback };
}

module.exports = { createJournal };
