"use strict";

const store = require("./store");

function push(state, record) {
  state.history.push(record);
}

function depth(state) {
  return state.history.length;
}

function undo(state) {
  if (state.history.length === 0) {
    return null;
  }
  const record = state.history.pop();
  const kind = record.kind;
  const nodeId = record.id;
  if (kind === "ADD") {
    state.nodes.delete(nodeId);
  } else if (kind === "UPDATE") {
    const node = store.findNode(state, nodeId);
    if (node === undefined) {
      return null;
    }
    node.cost = record.cost;
    node.power = record.power;
  } else if (kind === "REMOVE") {
    state.nodes.set(nodeId, record.node);
  } else if (kind === "LEARN") {
    const node = store.findNode(state, nodeId);
    if (node === undefined) {
      return null;
    }
    node.learned = false;
  } else {
    return null;
  }
  return { kind: kind, id: nodeId };
}

function clear(state) {
  state.history = [];
}

module.exports = { push, depth, undo, clear };
