"use strict";

function push(store, action) {
  store.history.push(action);
}

function depth(store) {
  return store.history.length;
}

function undo(store) {
  if (store.history.length === 0) {
    return "ERR NO_UNDO";
  }
  const action = store.history.pop();
  const kind = action.kind;
  if (kind === "ADD") {
    if (Object.prototype.hasOwnProperty.call(store.athletes, action.athId)) {
      delete store.athletes[action.athId];
    }
    return "OK UNDO ADD " + action.athId;
  }
  if (kind === "RECORD") {
    store.detachRecord(action.rid);
    return "OK UNDO RECORD " + action.rid;
  }
  if (kind === "EDIT") {
    const rec = store.findRecord(action.rid);
    if (rec !== null) {
      const prev = action.prev;
      rec.assign(prev[0], prev[1], prev[2], prev[3]);
    }
    return "OK UNDO EDIT " + action.rid;
  }
  if (kind === "DEL") {
    store.attachRecord(action.snap);
    return "OK UNDO DEL " + action.rid;
  }
  return "ERR NO_UNDO";
}

module.exports = { push, depth, undo };
