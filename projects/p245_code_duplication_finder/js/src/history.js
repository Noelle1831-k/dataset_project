"use strict";

const store = require("./store");

function record(state, kind, oldBlock) {
  state.history.push({ kind, block: store.cloneBlock(oldBlock) });
  while (state.history.length > store.MAX_HISTORY) {
    state.history.shift();
  }
}

function undo(state) {
  if (state.history.length === 0) {
    return { error: "ERR HISTORY", message: null };
  }
  const entry = state.history.pop();
  const old = entry.block;
  if (entry.kind === store.ADD) {
    store.removeBlock(state, old.id);
  } else if (entry.kind === store.UPDATE) {
    store.replaceBlock(state, store.cloneBlock(old));
  } else if (entry.kind === store.DELETE) {
    store.insertBlock(state, store.cloneBlock(old));
  }
  return { error: null, message: `OK UNDO ${entry.kind} ${old.id}` };
}

module.exports = { record, undo };
