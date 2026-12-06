"use strict";

const P = require("./parser");
const store = require("./store");

const MAX_HISTORY = 200;

function push(state) {
  const snap = { cw: state.cw, ch: state.ch, items: store.cloneItems(state) };
  state.hist.push(snap);
  if (state.hist.length > MAX_HISTORY) {
    state.hist.shift();
  }
  return state.hist.length;
}

function depth(state) {
  return state.hist.length;
}

function undo(state, steps) {
  if (steps < 1 || steps > state.hist.length) {
    return false;
  }
  const keep = state.hist.length - steps;
  const snap = state.hist[keep];
  state.hist.splice(keep, state.hist.length - keep);
  state.cw = snap.cw;
  state.ch = snap.ch;
  store.restoreItems(state, snap.items);
  return true;
}

function handle(state, tokens) {
  if (!P.argcIs(tokens, [1, 2])) {
    return ["ERR E_SYNTAX"];
  }
  if (!state.ready) {
    return ["ERR E_STATE"];
  }
  let steps = 1;
  if (tokens.length === 2) {
    const value = P.toInt(tokens[1]);
    if (value === null) {
      return ["ERR E_ARG"];
    }
    if (!P.inRange(value, 1, MAX_HISTORY)) {
      return ["ERR E_ARG"];
    }
    steps = value;
  }
  if (!undo(state, steps)) {
    return ["ERR E_UNDO"];
  }
  return ["OK UNDO " + steps + " " + state.hist.length];
}

module.exports = { MAX_HISTORY, push, depth, undo, handle };
