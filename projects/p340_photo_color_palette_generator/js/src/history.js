"use strict";

const store = require("./store");

const MAX_HISTORY = 128;

function record(state, kind, ident, indices, oldValues) {
  const entry = { kind: kind, ident: ident, indices: indices, oldValues: oldValues };
  state.history.push(entry);
  while (state.history.length > MAX_HISTORY) {
    state.history.shift();
  }
}

function depth(state) {
  return state.history.length;
}

function peekKind(state) {
  if (state.history.length === 0) {
    return null;
  }
  return state.history[state.history.length - 1].kind;
}

function applyUndo(state) {
  if (state.history.length === 0) {
    return null;
  }
  const entry = state.history.pop();
  if (entry.kind === "IMG") {
    store.dropImage(state, entry.ident);
    return { kind: "IMG", ident: entry.ident, restored: 0 };
  }
  const image = store.findImage(state, entry.ident);
  let restored = 0;
  if (image !== null) {
    for (let i = 0; i < entry.indices.length; i += 1) {
      image.cells[entry.indices[i]] = entry.oldValues[i];
      restored += 1;
    }
  }
  return { kind: entry.kind, ident: entry.ident, restored: restored };
}

function reset(state) {
  state.history = [];
}

module.exports = {
  MAX_HISTORY,
  record,
  depth,
  peekKind,
  applyUndo,
  reset,
};
