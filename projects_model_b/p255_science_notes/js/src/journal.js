"use strict";

function createJournal(limit = 64) {
  const states = [];

  function record(repo) {
    if (states.length >= limit) states.shift();
    states.push(repo.snapshot());
  }

  function undo(repo, steps) {
    const count = Math.min(steps, states.length);
    if (count === 0) return 0;
    const target = states[states.length - count];
    repo.restore(target);
    states.length -= count;
    return count;
  }

  return {
    states,
    record,
    undo,
    depth() { return states.length; },
  };
}

module.exports = { createJournal };
