"use strict";

const { cloneShape, findIndex, insertAt, removeAt } = require("./store");
const MAX_HISTORY = 1000;

function pushHistory(state, entry) {
  state.history.push(entry);
  if (state.history.length > MAX_HISTORY) {
    state.history.shift();
  }
}

function recordAdd(state, shapeId) {
  pushHistory(state, { kind: "add", id: shapeId });
}

function recordUpdate(state, before) {
  pushHistory(state, { kind: "update", before: cloneShape(before) });
}

function recordDelete(state, index, before) {
  pushHistory(state, {
    kind: "delete",
    index: index,
    before: cloneShape(before),
  });
}

function undoState(state) {
  if (state.history.length === 0) {
    return "ERR EMPTY";
  }
  const entry = state.history.pop();
  if (entry.kind === "add") {
    const index = findIndex(state.shapes, entry.id);
    if (index >= 0) {
      removeAt(state.shapes, index);
    }
  } else if (entry.kind === "update") {
    const index = findIndex(state.shapes, entry.before.id);
    if (index >= 0) {
      state.shapes[index] = cloneShape(entry.before);
    }
  } else {
    insertAt(state.shapes, entry.index, cloneShape(entry.before));
  }
  return "OK " + state.shapes.length;
}

module.exports = { recordAdd, recordUpdate, recordDelete, undoState };
