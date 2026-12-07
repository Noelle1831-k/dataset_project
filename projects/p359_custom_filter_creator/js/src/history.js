"use strict";

const store = require("./store");

const KIND_IMAGE = "IMAGE";
const KIND_FILTER = "FILTER";
const KIND_APPLY = "APPLY";

function recordImage(state, imageId) {
  state.history.push({ kind: KIND_IMAGE, id: imageId });
}

function recordFilter(state, filterId) {
  state.history.push({ kind: KIND_FILTER, id: filterId });
}

function recordApply(state, imageId, oldGrid) {
  state.history.push({ kind: KIND_APPLY, id: imageId, grid: oldGrid });
}

function historyDepth(state) {
  return state.history.length;
}

function undoLast(state) {
  if (state.history.length === 0) {
    return null;
  }
  const entry = state.history.pop();
  if (entry.kind === KIND_IMAGE) {
    store.removeImage(state, entry.id);
  } else if (entry.kind === KIND_FILTER) {
    store.removeFilter(state, entry.id);
  } else {
    const image = store.findImage(state, entry.id);
    if (image !== null) {
      image.grid = entry.grid;
    }
  }
  state.undos += 1;
  return entry;
}

module.exports = { recordImage, recordFilter, recordApply, historyDepth, undoLast };
