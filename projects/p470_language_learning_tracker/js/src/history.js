const { cloneState } = require("./store");

const HISTORY_MAX = 200;

function restore(state, snapshot) {
  const copy = cloneState(snapshot);
  state.goals = copy.goals;
  state.sessions = copy.sessions;
  state.words = copy.words;
}

function remember(history, state, action) {
  history.push({ snapshot: cloneState(state), action });
  if (history.length > HISTORY_MAX) {
    history.shift();
  }
}

function depth(history) {
  return history.length;
}

function peekAction(history) {
  if (!history.length) {
    return null;
  }
  return history[history.length - 1].action;
}

function undo(history, state) {
  if (!history.length) {
    return null;
  }
  const entry = history.pop();
  restore(state, entry.snapshot);
  return entry.action;
}

module.exports = { HISTORY_MAX, restore, remember, depth, peekAction, undo };
