"use strict";
function createJournal() {
  const frames = [];
  function record(registry) {
    frames.push(registry.snapshot());
  }
  function depth() {
    return frames.length;
  }
  function empty() {
    return frames.length === 0;
  }
  function rollback(registry, steps) {
    const actual = Math.min(steps, frames.length);
    if (actual > 0) {
      registry.restore(frames[frames.length - actual]);
      frames.splice(frames.length - actual, actual);
    }
    return actual;
  }
  function clear() {
    frames.splice(0, frames.length);
  }
  return { record, depth, empty, rollback, clear };
}
module.exports = { createJournal };
