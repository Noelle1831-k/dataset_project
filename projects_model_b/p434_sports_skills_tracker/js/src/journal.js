"use strict";

function createJournal() {
  const states = [];

  function record(state) {
    states.push(state);
  }

  function size() {
    return states.length;
  }

  function undo(steps) {
    if (steps < 1 || steps > states.length) return null;
    const state = states[states.length - steps];
    states.length -= steps;
    return state;
  }

  function isEmpty() {
    return states.length === 0;
  }

  function peek() {
    if (states.length === 0) return undefined;
    return states[states.length - 1];
  }

  return { record, size, undo, isEmpty, peek };
}

module.exports = { createJournal };
