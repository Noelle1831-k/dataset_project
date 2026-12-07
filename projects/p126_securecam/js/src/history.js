"use strict";

const parser = require("./parser");
const store = require("./store");

function push(state) {
  if (state.history.length >= store.MAX_HISTORY) {
    state.history.shift();
  }
  state.history.push(state.snapshot());
}

function depth(state) {
  return state.history.length;
}

function do_undo(state, tokens) {
  let steps = 0;
  if (tokens.length === 1) {
    steps = 1;
  } else if (tokens.length === 2) {
    const parsed = parser.parse_bounded(tokens[1], 0, 1000);
    if (parsed.code !== null) {
      return [parsed.code];
    }
    steps = parsed.value;
  } else {
    return ["ERR ARG_COUNT"];
  }
  const available = depth(state);
  let applied = steps;
  if (applied > available) {
    applied = available;
  }
  if (applied === 0) {
    return ["OK UNDO 0"];
  }
  const keep = available - applied;
  state.restore(state.history[keep]);
  state.history.length = keep;
  return ["OK UNDO " + applied];
}

function peek(state) {
  if (state.history.length === 0) {
    return null;
  }
  return state.history[state.history.length - 1];
}

module.exports = {
  push,
  depth,
  do_undo,
  peek,
};
