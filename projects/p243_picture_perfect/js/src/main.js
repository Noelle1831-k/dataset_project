"use strict";

const fs = require("fs");
const { splitLine } = require("./parser");
const { Store } = require("./store");
const mutations = require("./mutations");
const history = require("./history");
const query = require("./query");
const ranking = require("./ranking");
const analytics = require("./analytics");

function dispatch(store, tokens) {
  const command = tokens[0];
  if (command === "INIT") {
    return mutations.cmdInit(store, tokens);
  }
  if (command === "ADD") {
    return mutations.cmdAdd(store, tokens);
  }
  if (command === "PLACE") {
    return mutations.cmdPlace(store, tokens);
  }
  if (command === "TURN") {
    return mutations.cmdTurn(store, tokens);
  }
  if (command === "REMOVE") {
    return mutations.cmdRemove(store, tokens);
  }
  if (command === "UNDO") {
    return history.cmdUndo(store, tokens);
  }
  if (command === "FIT") {
    return ranking.cmdFit(store, tokens);
  }
  if (command === "EVAL") {
    return analytics.cmdEval(store, tokens);
  }
  if (command === "LIST") {
    return query.cmdList(store, tokens);
  }
  if (command === "QUERY") {
    return query.cmdQuery(store, tokens);
  }
  if (command === "RANK") {
    return ranking.cmdRank(store, tokens);
  }
  if (command === "STATS") {
    return analytics.cmdStats(store, tokens);
  }
  return ["ERR UNKNOWN"];
}

function main() {
  const input = fs.readFileSync(0, "utf8");
  const lines = input.split("\n");
  const store = new Store();
  for (let index = 0; index < lines.length; index += 1) {
    const tokens = splitLine(lines[index]);
    if (tokens.length === 0) {
      continue;
    }
    if (tokens[0] === "QUIT") {
      break;
    }
    const outputs = dispatch(store, tokens);
    for (const line of outputs) {
      console.log(line);
    }
  }
  return 0;
}

process.exitCode = main();
