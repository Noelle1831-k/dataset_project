"use strict";

const store = require("./store");

function push(state) {
  const snap = store.snapshot(state);
  if (state.history.length >= store.MAX_HISTORY) {
    state.history.shift();
  }
  state.history.push(snap);
  return state.history.length;
}

function undo(state) {
  if (state.history.length === 0) {
    return "ERR EMPTY";
  }
  const snap = state.history.pop();
  store.restore(state, snap);
  return null;
}

function depth(state) {
  return state.history.length;
}

function peekTick(state) {
  if (state.history.length === 0) {
    return state.tick;
  }
  return state.history[state.history.length - 1].tick;
}

module.exports = { push: push, undo: undo, depth: depth, peekTick: peekTick };
