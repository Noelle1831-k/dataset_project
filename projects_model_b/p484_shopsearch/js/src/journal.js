"use strict";

const { ProtocolError } = require("./lexer");

function createJournal(capacity = 100) {
  const states = [];
  let limit = capacity;

  function capture(state) {
    states.push(new Map(state));
    if (states.length > limit) {
      states.shift();
    }
  }

  function undo(registry, steps) {
    if (states.length === 0) {
      throw new ProtocolError("EMPTY", "nothing to roll back");
    }
    const take = Math.min(steps, states.length);
    const target = states[states.length - take];
    registry.restore(target);
    states.splice(states.length - take, take);
    return { undone: take, remaining: states.length };
  }

  function depth() {
    return states.length;
  }

  return { capture, undo, depth };
}

module.exports = { createJournal };
