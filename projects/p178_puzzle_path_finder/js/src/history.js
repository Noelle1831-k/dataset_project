"use strict";

const MAX_HISTORY = 50000;

function push(state, action) {
  state.history.push(action);
  if (state.history.length > MAX_HISTORY) {
    state.history.shift();
  }
}

function clear(state) {
  state.history = [];
}

function undo(state) {
  if (state.history.length === 0) {
    return null;
  }
  const action = state.history.pop();
  const kind = action[0];
  if (kind === "P") {
    state.setArrow(action[1], action[2], null);
  } else if (kind === "R") {
    state.setArrow(action[1], action[2], action[3]);
  } else if (kind === "S") {
    state.pos = [action[1], action[2]];
    state.moves = action[3];
    state.won = action[4] === 1;
  }
  return kind;
}

module.exports = { push, clear, undo };
