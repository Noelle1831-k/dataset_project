"use strict";
/** Snapshot stacks supporting reversible harmonic edits. */
const { InputError } = require("./lexer");

function cloneLoop(loop) {
  const chords = {};
  for (const [slot, chord] of Object.entries(loop.chords)) {
    chords[slot] = { ...chord };
  }
  return { id: loop.id, tempo: loop.tempo, key: loop.key, chords };
}

function createJournal() {
  const stacks = new Map();

  return {
    record(loop) {
      if (!stacks.has(loop.id)) {
        stacks.set(loop.id, []);
      }
      stacks.get(loop.id).push(cloneLoop(loop));
    },
    depth(loopId) {
      return (stacks.get(loopId) || []).length;
    },
    rollback(loopId, steps) {
      const stack = stacks.get(loopId) || [];
      if (stack.length === 0) {
        throw new InputError("ERR EMPTY");
      }
      if (steps > stack.length) {
        throw new InputError("ERR RANGE");
      }
      const snapshot = stack[stack.length - steps];
      stack.splice(stack.length - steps, steps);
      return snapshot;
    },
    clear(loopId) {
      stacks.delete(loopId);
    },
  };
}

module.exports = { createJournal };
