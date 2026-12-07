"use strict";

const store = require("./store");

const MAX_DEPTH = 64;

function push(history, state) {
  history.push(store.cloneState(state));
  while (history.length > MAX_DEPTH) {
    history.shift();
  }
  return history.length;
}

function pop(history) {
  if (history.length === 0) {
    return null;
  }
  return history.pop();
}

function depth(history) {
  return history.length;
}

function restore(state, snapshot) {
  if (snapshot === null || snapshot === undefined) {
    return false;
  }
  state.cars = snapshot.cars;
  state.results = snapshot.results;
  state.seq = snapshot.seq;
  return true;
}

function rewind(history, state) {
  return restore(state, pop(history));
}

module.exports = { MAX_DEPTH, push, pop, depth, restore, rewind };
