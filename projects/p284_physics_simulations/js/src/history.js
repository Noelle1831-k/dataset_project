"use strict";

const { ParseError, parseInteger, parseId } = require("./parser");
const store = require("./store");

const MAX_HISTORY = 2000;

function record(env) {
  env.history.push(store.snapshotEnvironment(env));
  if (env.history.length > MAX_HISTORY) {
    env.history.shift();
  }
}

function undo(env, count) {
  if (count > env.history.length) {
    throw new ParseError("HISTORY");
  }
  for (let index = 0; index < count; index += 1) {
    const snapshot = env.history.pop();
    store.restoreEnvironment(env, snapshot);
  }
}

function handleUndo(tokens, environments) {
  if (tokens.length !== 2) {
    throw new ParseError("SYNTAX");
  }
  const envId = parseId(tokens[0]);
  const env = store.getEnvironment(environments, envId);
  if (env === undefined) {
    throw new ParseError("NO_ENV");
  }
  const count = parseInteger(tokens[1], 1, 2000);
  undo(env, count);
  return "OK UNDO " + env.envId + " " + env.tick + " " + env.history.length;
}

module.exports = { MAX_HISTORY, record, undo, handleUndo };
