"use strict";

const { ProtocolError } = require("./lexer");

function createJournal() {
  const frames = [];

  function push(roster, tick, label) {
    frames.push({ roster, tick, label });
  }

  function size() {
    return frames.length;
  }

  function rollback(steps) {
    if (frames.length === 0) throw new ProtocolError("EMPTY");
    if (steps > frames.length) throw new ProtocolError("RANGE");
    const index = frames.length - steps;
    const frame = frames[index];
    frames.splice(index, steps);
    return { roster: frame.roster, tick: frame.tick };
  }

  function labels() {
    return frames.map((frame) => frame.label);
  }

  return { push, size, rollback, labels };
}

module.exports = { createJournal };
