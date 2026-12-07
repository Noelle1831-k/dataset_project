"use strict";

const MAX_HISTORY = 256;

function createJournal() {
  let snapshots = [];
  let actions = [];

  function clear() {
    snapshots = [];
    actions = [];
  }

  function record(action, snapshot) {
    snapshots.push(snapshot);
    actions.push(action);
    if (snapshots.length > MAX_HISTORY) {
      snapshots.shift();
      actions.shift();
    }
  }

  function undo() {
    if (snapshots.length === 0) return undefined;
    const action = actions.pop();
    const snapshot = snapshots.pop();
    return { action: action, snapshot: snapshot };
  }

  function history() {
    return actions.slice();
  }

  function size() {
    return snapshots.length;
  }

  return { clear, record, undo, history, size };
}

module.exports = { createJournal, MAX_HISTORY };
