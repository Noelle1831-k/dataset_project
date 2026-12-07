"use strict";

const fs = require("fs");
const { ERR, arity, intArg, tokenize } = require("./parser");
const { createState, newState } = require("./store");
const { buyCommand, sellCommand } = require("./mutations");
const { undoCommand } = require("./history");
const { queryCommand } = require("./query");
const { rankCommand } = require("./ranking");
const { statsCommand } = require("./analytics");

function initCommand(state, tokens) {
  if (!arity(tokens, 3)) {
    return ERR.ARGS;
  }
  const cash = intArg(tokens, 1);
  const capacity = intArg(tokens, 2);
  if (cash === null || capacity === null) {
    return ERR.ARGS;
  }
  if (cash < 0 || capacity < 0) {
    return ERR.RANGE;
  }
  const fresh = newState(cash, capacity);
  state.ready = fresh.ready;
  state.cash = fresh.cash;
  state.capacity = fresh.capacity;
  state.tick = 0;
  state.holding = 0;
  state.cogs = 0;
  state.skus = {};
  state.history = [];
  return "OK INIT " + cash + " " + capacity;
}

const HANDLERS = {
  INIT: initCommand,
  BUY: buyCommand,
  SELL: sellCommand,
  QUERY: queryCommand,
  RANK: rankCommand,
  STATS: statsCommand,
  UNDO: undoCommand,
};

function dispatch(state, tokens) {
  const handler = HANDLERS[tokens[0]];
  if (handler === undefined) {
    return ERR.CMD;
  }
  return handler(state, tokens);
}

function run(text) {
  const state = createState();
  const lines = text.split("\n");
  for (let i = 0; i < lines.length; i += 1) {
    const tokens = tokenize(lines[i]);
    if (tokens.length === 0) {
      continue;
    }
    if (tokens[0] === "QUIT") {
      break;
    }
    console.log(dispatch(state, tokens));
  }
}

function main() {
  const input = fs.readFileSync(0, "utf8");
  run(input);
  return 0;
}

main();
