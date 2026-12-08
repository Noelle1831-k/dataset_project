"use strict";

const lex = require("./lexer");

const JOURNAL_STEPS_MAX = 32;
const JOURNAL_DEPTH_MAX = 2048;

function createJournal() {
  const frames = [];

  return {
    depth() {
      return frames.length;
    },

    push(label, snapshot) {
      if (frames.length >= JOURNAL_DEPTH_MAX) {
        throw new lex.ParseError("LIMIT", "journal is full");
      }
      frames.push({ label: label, snapshot: snapshot });
    },

    peek() {
      if (frames.length === 0) {
        return undefined;
      }
      return frames[frames.length - 1];
    },

    rollback(registry, steps) {
      if (frames.length === 0) {
        throw new lex.ParseError("EMPTY", "no journal history");
      }
      if (steps < 1 || steps > frames.length) {
        throw new lex.ParseError("RANGE", "rollback depth");
      }
      const index = frames.length - steps;
      const frame = frames[index];
      registry.restore(frame.snapshot);
      frames.length = index;
      return frame.label;
    },

    labels() {
      return frames.map((frame) => frame.label);
    },
  };
}

module.exports = { JOURNAL_STEPS_MAX, createJournal };
