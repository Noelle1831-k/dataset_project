"use strict";

const { ProtocolError } = require("./lexer");

function createJournal() {
  const frames = [];
  return {
    record(snapshot) {
      frames.push(new Map(snapshot));
    },
    size() {
      return frames.length;
    },
    rollback(steps) {
      if (frames.length === 0) {
        throw new ProtocolError("EMPTY");
      }
      if (!Number.isInteger(steps) || steps < 1) {
        throw new ProtocolError("ARG");
      }
      const applied = steps > frames.length ? frames.length : steps;
      const position = frames.length - applied;
      const restored = new Map(frames[position]);
      frames.length = position;
      return { snapshot: restored, applied };
    },
  };
}

module.exports = { createJournal };
