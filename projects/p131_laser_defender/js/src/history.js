const MAX_HISTORY = 64;
const CORE_KEYS = ["ship", "tick", "score", "kills", "damage", "entities"];

function clone(value) {
  return JSON.parse(JSON.stringify(value));
}

function capture(state) {
  const snapshot = {};
  for (const key of CORE_KEYS) {
    snapshot[key] = clone(state[key]);
  }
  return snapshot;
}

function push(state) {
  state.history.push(capture(state));
  if (state.history.length > MAX_HISTORY) {
    state.history.shift();
  }
}

function depth(state) {
  return state.history.length;
}

function undo(state, amount) {
  if (amount < 1 || amount > MAX_HISTORY) {
    return "ARG";
  }
  const depthNow = depth(state);
  if (amount > depthNow) {
    return "HISTORY";
  }
  const snapshot = state.history[depthNow - amount];
  for (const key of CORE_KEYS) {
    state[key] = clone(snapshot[key]);
  }
  state.history.length = depthNow - amount;
  return null;
}

module.exports = { MAX_HISTORY, CORE_KEYS, capture, push, depth, undo };
