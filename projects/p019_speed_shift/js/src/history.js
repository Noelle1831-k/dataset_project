"use strict";

const parser = require("./parser");
const store = require("./store");

const MAX_HISTORY = 1024;

function record(engine, kind, ident) {
  const entry = { kind: kind, id: ident, snap: store.snapshot(engine) };
  if (engine.history.length >= MAX_HISTORY) {
    engine.history.shift();
  }
  engine.history.push(entry);
}

function depth(engine) {
  return engine.history.length;
}

function undo(engine) {
  if (engine.history.length === 0) {
    return null;
  }
  const entry = engine.history.pop();
  store.restore(engine, entry.snap);
  return { kind: entry.kind, id: entry.id };
}

function undoCommand(engine, tokens) {
  if (tokens.length > 1) {
    throw new parser.CliError("EXTRA_ARGS");
  }
  const result = undo(engine);
  if (result === null) {
    throw new parser.CliError("EMPTY_HISTORY");
  }
  return ["OK UNDO " + result.kind + " " + result.id + " depth=" + depth(engine)];
}

module.exports = { MAX_HISTORY, record, depth, undo, undoCommand };
