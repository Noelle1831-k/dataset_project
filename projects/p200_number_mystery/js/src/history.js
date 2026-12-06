"use strict";

const { MAX_UNDO } = require("./store");

function push(store, kind, lid, snap) {
  if (store.history.length >= MAX_UNDO) {
    store.history.shift();
  }
  store.history.push({ kind: kind, id: lid, snap: snap });
}

function depth(store) {
  return store.history.length;
}

function peek(store) {
  if (store.history.length === 0) {
    return null;
  }
  return store.history[store.history.length - 1];
}

function undo(store, toks) {
  if (toks.length !== 1) {
    return ["ERR SYNTAX"];
  }
  if (depth(store) === 0) {
    return ["ERR NO_UNDO"];
  }
  const entry = store.history.pop();
  const kind = entry.kind;
  const lid = entry.id;
  if (kind === "LEVEL") {
    store.remove(lid);
    return ["UNDO LEVEL " + lid];
  }
  const level = store.get(lid);
  if (level === null) {
    return ["ERR NO_LEVEL"];
  }
  level.restore(entry.snap);
  if (kind === "ANSWER") {
    return ["UNDO ANSWER " + lid];
  }
  return ["UNDO HINT " + lid];
}

function reset(store) {
  store.history = [];
  return true;
}

module.exports = { push, depth, peek, undo, reset };
