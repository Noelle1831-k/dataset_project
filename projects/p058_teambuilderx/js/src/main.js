"use strict";

const fs = require("fs");
const { tokenize } = require("./parser");
const { createState } = require("./store");
const { createHistory, cmdUndo } = require("./history");
const {
  cmdInit,
  cmdSign,
  cmdTrain,
  cmdRelease,
  cmdMatch,
} = require("./mutations");
const { cmdQuery } = require("./query");

function dispatch(state, history, tokens) {
  const command = tokens[0].toUpperCase();
  const args = tokens.slice(1);
  if (command === "INIT") {
    return cmdInit(state, history, args);
  }
  if (command === "SIGN") {
    return cmdSign(state, history, args);
  }
  if (command === "TRAIN") {
    return cmdTrain(state, history, args);
  }
  if (command === "RELEASE") {
    return cmdRelease(state, history, args);
  }
  if (command === "MATCH") {
    return cmdMatch(state, history, args);
  }
  if (command === "QUERY") {
    return cmdQuery(state, args);
  }
  if (command === "UNDO") {
    if (args.length !== 1) {
      return "ERR SYNTAX";
    }
    return cmdUndo(state, history, args[0]);
  }
  return "ERR SYNTAX";
}

function main() {
  const state = createState();
  const history = createHistory();
  const input = fs.readFileSync(0, "utf8");
  const lines = input.split(/\r?\n/);
  for (const rawLine of lines) {
    const tokens = tokenize(rawLine);
    if (tokens.length === 0) {
      continue;
    }
    const command = tokens[0].toUpperCase();
    if (command === "QUIT") {
      if (tokens.length === 1) {
        break;
      }
      console.log("ERR SYNTAX");
      continue;
    }
    console.log(dispatch(state, history, tokens));
  }
}

if (require.main === module) {
  main();
}
