function capture(state, action) {
  const players = new Map();
  for (const [pid, player] of state.players.entries()) {
    players.set(pid, player.clone());
  }
  return {
    action,
    initialized: state.initialized,
    target: state.target,
    players,
  };
}

function push(history, snapshot) {
  history.push(snapshot);
}

function restore(state, snapshot) {
  state.initialized = snapshot.initialized;
  state.target = snapshot.target;
  state.players = snapshot.players;
}

function undo(history, state) {
  if (history.length === 0) {
    return null;
  }
  const snapshot = history.pop();
  restore(state, snapshot);
  return snapshot.action;
}

function clear(history) {
  history.length = 0;
}

module.exports = { capture, push, restore, undo, clear };
