"use strict";

const SCALAR_KEYS = [
  "init", "hp", "maxhp", "ammo", "score", "tick", "x",
  "kills", "combo", "best", "power", "armor", "ammo_up",
];

const store = require("./store");

function snapshot(state) {
  const snap = {};
  for (const key of SCALAR_KEYS) {
    snap[key] = state[key];
  }
  snap.enemies = state.enemies.map((record) => Object.assign({}, record));
  return snap;
}

function restore(state, snap) {
  for (const key of SCALAR_KEYS) {
    state[key] = snap[key];
  }
  state.enemies = snap.enemies.map((record) => Object.assign({}, record));
}

function push(state) {
  state.history.push(snapshot(state));
  while (state.history.length > store.MAX_HISTORY) {
    state.history.shift();
  }
}

function depth(state) {
  return state.history.length;
}

function undo(state) {
  if (state.history.length === 0) {
    return "ERR EMPTY";
  }
  const snap = state.history.pop();
  restore(state, snap);
  return "UNDO " + state.tick + " " + state.score;
}

module.exports = { snapshot, restore, push, depth, undo };
