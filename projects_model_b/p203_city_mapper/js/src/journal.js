"use strict";
// Bounded snapshot journal and rollback semantics.
const { CityError } = require("./domain");
const MAX_DEPTH = 1200;

function createJournal() {
  let states = [];

  function reset(state) {
    states = [state];
  }

  function record(state) {
    states.push(state);
    if (states.length > MAX_DEPTH) states.shift();
  }

  function depth() {
    return states.length - 1;
  }

  function rollback(steps) {
    if (steps < 1 || steps > depth()) throw new CityError("EMPTY");
    const target = states[states.length - steps - 1];
    states.splice(states.length - steps, steps);
    return target;
  }

  return { reset, record, depth, rollback };
}

module.exports = { MAX_DEPTH, createJournal };
