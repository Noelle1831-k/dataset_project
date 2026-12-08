'use strict';

function createJournal() {
  const states = [];
  const actions = [];

  function recordState(action, state) {
    states.push(state);
    actions.push(action);
  }

  function depth() {
    return states.length;
  }

  function history() {
    return actions.slice();
  }

  function rollback(repository, steps) {
    if (steps < 1 || steps > states.length) return null;
    for (let i = 0; i < steps; i += 1) {
      const state = states.pop();
      actions.pop();
      repository.restore(state);
    }
    return steps;
  }

  return { recordState, depth, history, rollback };
}

module.exports = { createJournal };
