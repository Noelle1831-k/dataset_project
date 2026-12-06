"use strict";

const store = require("./store");

function record(state, action, shape) {
  state.history.push({ type: action, shape: store.copyShape(shape) });
  if (state.history.length > store.MAX_HISTORY) {
    state.history.shift();
  }
}

function undo(state) {
  if (state.history.length === 0) {
    return null;
  }
  const rec = state.history.pop();
  const shape = rec.shape;
  if (rec.type === "DEF") {
    const index = store.findIndex(state, shape.id);
    if (index >= 0) {
      store.removeAt(state, index);
    }
    return rec;
  }
  const index = store.findIndex(state, shape.id);
  const restored = store.copyShape(shape);
  if (index >= 0) {
    state.shapes[index] = restored;
  } else if (!store.addShape(state, restored)) {
    return "FULL";
  }
  return rec;
}

function cmdUndo(state, toks) {
  if (toks.length !== 1) {
    console.log("ERR SYNTAX");
    return false;
  }
  const rec = undo(state);
  if (rec === null) {
    console.log("ERR EMPTY");
    return false;
  }
  if (rec === "FULL") {
    console.log("ERR FULL");
    return false;
  }
  console.log("OK UNDO " + rec.type + " " + rec.shape.id);
  return true;
}

module.exports = { record, undo, cmdUndo };
