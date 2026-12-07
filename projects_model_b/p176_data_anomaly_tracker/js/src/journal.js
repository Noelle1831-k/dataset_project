'use strict';

function createJournal() {
  const snapshots = [];
  const actions = [];

  function record(registry, action) {
    snapshots.push(registry.snapshot());
    actions.push(action);
  }

  function depth() {
    return snapshots.length;
  }

  function lastAction() {
    return actions.length > 0 ? actions[actions.length - 1] : 'NONE';
  }

  function rollback(registry, steps) {
    if (steps < 1) throw new Error('BAD_ARG');
    if (snapshots.length === 0) throw new Error('EMPTY');
    if (steps > snapshots.length) throw new Error('BAD_ARG');
    const target = snapshots.length - steps;
    snapshots.splice(target, steps);
    actions.splice(target, steps);
    registry.restore(target === 0 ? {} : snapshots[target - 1]);
    return { undone: steps, remaining: snapshots.length };
  }

  return { record, depth, lastAction, rollback };
}

module.exports = { createJournal };
