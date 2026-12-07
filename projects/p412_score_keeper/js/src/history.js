"use strict";

const parser = require("./parser");
const store = require("./store");

function parseCount(args) {
  if (args.length === 0) {
    return { ok: true, count: 1 };
  }
  if (args.length > 1) {
    return { ok: false, count: 0 };
  }
  const value = parser.parseInteger(args[0]);
  if (value === null || value < 1 || value > 1000) {
    return { ok: false, count: 0 };
  }
  return { ok: true, count: value };
}

function handleUndo(state, args) {
  if (!state.active) {
    return ["ERR STATE"];
  }
  const parsed = parseCount(args);
  if (!parsed.ok) {
    if (args.length > 1) {
      return ["ERR UNDO_ARGS"];
    }
    return ["ERR UNDO_RANGE"];
  }
  const removed = store.undoEvents(state, parsed.count);
  const remaining = state.events.length;
  return ["OK UNDO n=" + removed + " left=" + remaining];
}

module.exports = { parseCount, handleUndo };
