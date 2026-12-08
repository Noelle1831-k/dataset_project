"use strict";
/** Indexed loop repository exposed as a small factory object. */
function createRegistry() {
  const loops = new Map();

  return {
    exists(loopId) {
      return loops.has(loopId);
    },
    get(loopId) {
      return loops.get(loopId);
    },
    insert(loop) {
      loops.set(loop.id, loop);
    },
    replace(loop) {
      loops.set(loop.id, loop);
    },
    allLoops() {
      return [...loops.keys()].sort().map((loopId) => loops.get(loopId));
    },
    loopCount() {
      return loops.size;
    },
    chordCount() {
      let total = 0;
      for (const loop of loops.values()) {
        total += Object.keys(loop.chords).length;
      }
      return total;
    },
  };
}

module.exports = { createRegistry };
