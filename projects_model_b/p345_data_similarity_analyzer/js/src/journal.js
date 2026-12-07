"use strict";

function createJournal(initialState = {}) {
  const base = Object.assign({}, initialState);
  const snapshots = [base];
  const actions = [];

  function record(action, state) {
    snapshots.push(state);
    actions.push(action);
    return snapshots.length - 1;
  }

  function version() {
    return snapshots.length - 1;
  }

  function rollback(steps) {
    if (!Number.isInteger(steps) || steps < 0 || steps >= snapshots.length) {
      return null;
    }
    const target = snapshots.length - 1 - steps;
    const state = snapshots[target];
    snapshots.length = target + 1;
    actions.length = target;
    return { state, version: target };
  }

  function lastAction() {
    return actions.length > 0 ? actions[actions.length - 1] : "BASE";
  }

  return { record, version, rollback, lastAction };
}

module.exports = { createJournal };
