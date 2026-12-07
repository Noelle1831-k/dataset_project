"use strict";

const store = require("./store");

function recordAdd(state, bodyId) {
  state.history.push({ kind: "add", id: bodyId, body: null });
}

function recordUpdate(state, body) {
  state.history.push({ kind: "update", id: body.id, body: store.snapshot(body) });
}

function recordDelete(state, body) {
  state.history.push({ kind: "delete", id: body.id, body: store.snapshot(body) });
}

function stackDepth(state) {
  return state.history.length;
}

function restoreBody(state, entry) {
  if (entry.kind === "add") {
    store.remove(state, entry.id);
    return "add";
  }
  state.bodies.set(entry.id, store.snapshot(entry.body));
  if (entry.kind === "update") {
    return "update";
  }
  return "delete";
}

function undo(state) {
  if (stackDepth(state) === 0) {
    return null;
  }
  const entry = state.history.pop();
  if (entry.kind !== "add" && entry.body === null) {
    return null;
  }
  return restoreBody(state, entry);
}

module.exports = {
  recordAdd,
  recordUpdate,
  recordDelete,
  stackDepth,
  restoreBody,
  undo,
};
