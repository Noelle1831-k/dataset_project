"use strict";

const fs = require("fs");
const parser = require("./parser");
const storeModule = require("./store");
const mutations = require("./mutations");
const history = require("./history");
const analytics = require("./analytics");
const ranking = require("./ranking");
const query = require("./query");

function dispatch(store, hist, tokens) {
  const command = tokens[0];
  const args = tokens.slice(1);
  if (command === "ADD") {
    return mutations.cmdAdd(store, hist, args);
  }
  if (command === "SET") {
    return mutations.cmdSet(store, hist, args);
  }
  if (command === "DEL") {
    return mutations.cmdDel(store, hist, args);
  }
  if (command === "UNDO") {
    if (args.length !== 0) {
      return "ERR ARG";
    }
    return history.cmdUndo(store, hist);
  }
  if (command === "EST") {
    return analytics.cmdEst(store, args);
  }
  if (command === "RANK") {
    return ranking.cmdRank(store, args);
  }
  if (command === "STATS") {
    return analytics.cmdStats(store, args);
  }
  return "ERR COMMAND";
}

function run(input) {
  const store = storeModule.initStore();
  const hist = history.initHistory();
  const output = [];
  for (const line of input.split(/\r?\n/)) {
    const tokens = parser.tokenize(line);
    if (tokens.length === 0) {
      continue;
    }
    if (tokens[0] === "QUIT") {
      break;
    }
    const result = dispatch(store, hist, tokens);
    if (result.length > 0) {
      output.push(result);
    }
  }
  if (output.length > 0) {
    process.stdout.write(output.join("\n") + "\n");
  }
}

function main() {
  const text = fs.readFileSync(0, "utf8");
  run(text);
}

main();

module.exports = { dispatch, run, main };
