"use strict";
// Bounded undo journal containing detached registry snapshots.
function createJournal(limit = 64) {
  const frames = [];
  let sequence = 0;

  function record(state) {
    sequence += 1;
    frames.push({ sequence, state });
    if (frames.length > limit) frames.shift();
  }

  function available() {
    return frames.length;
  }

  function rollback(steps, restore) {
    if (frames.length === 0) return { ok: false, code: "EMPTY" };
    if (steps > frames.length) return { ok: false, code: "RANGE" };
    const start = frames.length - steps;
    const target = frames[start].state;
    frames.splice(start, steps);
    restore(target);
    return { ok: true, steps, history: frames.length };
  }

  return { record, available, rollback };
}

module.exports = { createJournal };
