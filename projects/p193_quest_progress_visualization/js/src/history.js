const store = require("./store");

const MAX_HISTORY = 64;

function record(state) {
  const snapshots = state.history;
  if (snapshots.length >= MAX_HISTORY) {
    snapshots.shift();
  }
  snapshots.push(store.copyQuests(state.quests));
}

function undo(state) {
  const snapshots = state.history;
  if (snapshots.length === 0) {
    return false;
  }
  state.quests = snapshots.pop();
  return true;
}

function clear(state) {
  state.history.length = 0;
}

function available(state) {
  return state.history.length > 0;
}

function depth(state) {
  return state.history.length;
}

function latestSize(state) {
  if (state.history.length === 0) {
    return 0;
  }
  return state.history[state.history.length - 1].length;
}

module.exports = { MAX_HISTORY, record, undo, clear, available, depth, latestSize };
