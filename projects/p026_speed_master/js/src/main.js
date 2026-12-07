"use strict";

const fs = require("fs");

const analytics = require("./analytics");
const history = require("./history");
const mutations = require("./mutations");
const parser = require("./parser");
const query = require("./query");
const ranking = require("./ranking");
const { Store } = require("./store");

function cmdUndo(store, stack, tokens) {
  if (tokens.length !== 1) {
    return ["ERR ARGS"];
  }
  return stack.rewind(store);
}

const COMMANDS = {
  CAR: mutations.cmdCar,
  TRACK: mutations.cmdTrack,
  RUN: mutations.cmdRun,
  UNDO: cmdUndo,
  BEST: ranking.cmdBest,
  QUERY: query.cmdQuery,
  STATS: analytics.cmdStats,
};

function dispatch(store, stack, tokens) {
  const name = parser.commandName(tokens);
  if (name === null) {
    return [];
  }
  if (name === "QUIT") {
    return null;
  }
  const handler = COMMANDS[name];
  if (handler === undefined) {
    return ["ERR UNKNOWN"];
  }
  return handler(store, stack, tokens);
}

function serve(text) {
  const store = new Store();
  const stack = new history.UndoStack();
  const out = [];
  const lines = text.split("\n");
  for (let i = 0; i < lines.length; i += 1) {
    const tokens = parser.tokenize(lines[i]);
    if (tokens.length === 0) {
      continue;
    }
    const reply = dispatch(store, stack, tokens);
    if (reply === null) {
      break;
    }
    for (let row = 0; row < reply.length; row += 1) {
      out.push(reply[row]);
    }
  }
  if (out.length > 0) {
    process.stdout.write(out.join("\n") + "\n");
  }
  return 0;
}

function main() {
  const text = fs.readFileSync(0, "utf8");
  return serve(text);
}

if (require.main === module) {
  process.exitCode = main();
}

module.exports = { dispatch, serve, main, COMMANDS };
