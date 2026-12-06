"use strict";

const { applyOp } = require("./mutations");
const { MAX_OPS, resetRuntime } = require("./store");

function record(ops, op) {
  if (ops.length >= MAX_OPS) {
    return "LIMIT";
  }
  ops.push(op);
  return null;
}

function replay(state, ops) {
  state.budget = state.baseBudget;
  resetRuntime(state);
  for (const op of ops) {
    const error = applyOp(state, op);
    if (error !== null) {
      return error;
    }
  }
  return null;
}

function undo(state, ops, count) {
  if (count <= 0 || count > ops.length) {
    return "UNDO_RANGE";
  }
  ops.splice(ops.length - count, count);
  return replay(state, ops);
}

module.exports = { record, replay, undo };
