"use strict";

const fs = require("fs");
const { cmdStats } = require("./analytics");
const { cmdUndo } = require("./history");
const { cmdCar, cmdDrift, cmdInit, cmdSelect } = require("./mutations");
const { tokenize } = require("./parser");
const { cmdQuery } = require("./query");
const { Store } = require("./store");

function dispatch(tokens, store) {
  const command = tokens[0];
  if (command === "INIT") {
    return cmdInit(tokens, store);
  }
  if (command === "CAR") {
    return cmdCar(tokens, store);
  }
  if (command === "SELECT") {
    return cmdSelect(tokens, store);
  }
  if (command === "DRIFT") {
    return cmdDrift(tokens, store);
  }
  if (command === "UNDO") {
    return cmdUndo(tokens, store);
  }
  if (command === "QUERY") {
    return cmdQuery(tokens, store);
  }
  if (command === "STATS") {
    return cmdStats(tokens, store);
  }
  return "ERR UNKNOWN_CMD";
}

function run() {
  const store = new Store();
  const input = fs.readFileSync(0, "utf8");
  for (const line of input.split(/\r?\n/)) {
    const tokens = tokenize(line);
    if (tokens.length === 0) {
      continue;
    }
    if (tokens[0] === "QUIT") {
      if (tokens.length === 1) {
        break;
      }
      console.log("ERR SYNTAX");
      continue;
    }
    const result = dispatch(tokens, store);
    if (Array.isArray(result)) {
      for (const output of result) {
        console.log(output);
      }
    } else {
      console.log(result);
    }
  }
}

run();
