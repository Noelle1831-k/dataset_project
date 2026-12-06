"use strict";

const parser = require("./parser");
const store = require("./store");

const MAX_HISTORY = 512;
const snapshots = [];

function record(world) {
  if (snapshots.length >= MAX_HISTORY) {
    snapshots.shift();
  }
  snapshots.push(store.copyWorld(world));
}

function clearHistory() {
  snapshots.length = 0;
}

function depth() {
  return snapshots.length;
}

function undoCommand(world, tokens) {
  if (tokens.length !== 2) {
    return { ok: false, data: "ARGS" };
  }
  const count = parser.parseBounded(tokens[1], 1, MAX_HISTORY);
  if (count === null) {
    return { ok: false, data: "TROOPS" };
  }
  if (count > snapshots.length) {
    return { ok: false, data: "NO_HISTORY" };
  }
  for (let step = 0; step < count; step += 1) {
    const snapshot = snapshots.pop();
    world.provinces = snapshot.provinces;
  }
  return { ok: true, data: `UNDO ${count}` };
}

module.exports = { MAX_HISTORY, record, clearHistory, depth, undoCommand };
