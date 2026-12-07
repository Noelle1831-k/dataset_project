"use strict";

const store = require("./store");

const MAX_DEPTH = 100;
let snapshots = [];

function reset() {
  snapshots = [];
}

function push(state) {
  snapshots.push(store.cloneState(state));
  while (snapshots.length > MAX_DEPTH) {
    snapshots.shift();
  }
}

function pop() {
  if (snapshots.length === 0) {
    return null;
  }
  return snapshots.pop();
}

function restore(state, snapshot) {
  state.budget = snapshot.budget;
  state.rosterLimit = snapshot.rosterLimit;
  state.tick = snapshot.tick;
  state.points = snapshot.points;
  state.wins = snapshot.wins;
  state.draws = snapshot.draws;
  state.losses = snapshot.losses;
  state.matches = snapshot.matches;
  state.players = snapshot.players;
  return state.players.length;
}

function depth() {
  return snapshots.length;
}

module.exports = { MAX_DEPTH, reset, push, pop, restore, depth };
