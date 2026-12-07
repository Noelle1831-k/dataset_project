"use strict";

const domain = require("./domain");
const MAX_FRAMES = 256;

function createJournal() {
  const frames = [];
  return {
    depth() { return frames.length; },
    empty() { return frames.length === 0; },
    checkpoint() { return frames.length; },
    record(store) {
      if (frames.length >= MAX_FRAMES) frames.shift();
      frames.push(store.snapshot());
    },
    rollback(store, count) {
      const frame = frames[frames.length - count];
      frames.splice(frames.length - count, count);
      store.restore(frame);
      return count;
    },
    inspect() {
      return frames.map((frame) => frame.length);
    },
  };
}

module.exports = { MAX_FRAMES, createJournal };
