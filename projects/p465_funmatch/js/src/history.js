"use strict";

const store = require("./store");

const SNAPSHOT_FIELDS = ["score", "moves", "matches", "streak", "best", "pending", "status"];

function snapshot(game) {
  const snap = { state: game.state.slice() };
  for (const field of SNAPSHOT_FIELDS) {
    snap[field] = game[field];
  }
  return snap;
}

function pushHistory(game) {
  const stack = game.history;
  if (stack.length >= store.HISTORY_LIMIT) {
    stack.shift();
  }
  stack.push(snapshot(game));
}

function restoreHistory(game) {
  const stack = game.history;
  if (stack.length === 0) {
    return false;
  }
  const snap = stack.pop();
  game.state = snap.state.slice();
  for (const field of SNAPSHOT_FIELDS) {
    game[field] = snap[field];
  }
  return true;
}

module.exports = { snapshot, pushHistory, restoreHistory };
