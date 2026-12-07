"use strict";

const { DomainFailure, cloneState } = require("./domain");

function createJournal() {
  let states = [];
  let labels = [];
  let events = 0;

  function reset(state, label) {
    states = [cloneState(state)];
    labels = [label];
    events = 1;
  }

  function record(state, label) {
    states.push(cloneState(state));
    labels.push(label);
    events += 1;
  }

  function depth() {
    if (states.length === 0) {
      return 0;
    }
    return states.length - 1;
  }

  function rollback(steps) {
    if (states.length === 0 || steps > depth()) {
      throw new DomainFailure("ERR HISTORY");
    }
    const index = states.length - steps - 1;
    const restored = cloneState(states[index]);
    states = states.slice(0, index + 1);
    labels = labels.slice(0, index + 1);
    events = states.length;
    return restored;
  }

  function lastLabel() {
    return labels.length === 0 ? "NONE" : labels[labels.length - 1];
  }

  return {
    reset,
    record,
    depth,
    rollback,
    lastLabel,
    get events() {
      return events;
    },
  };
}

module.exports = { createJournal };
