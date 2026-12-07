"use strict";

const fs = require("fs");
const syntax = require("./parser.js");
const { Store } = require("./store.js");
const { History } = require("./history.js");
const mutations = require("./mutations.js");
const query = require("./query.js");
const ranking = require("./ranking.js");
const analytics = require("./analytics.js");

function dispatch(store, history, tokens) {
  const name = syntax.normalizeCommand(tokens[0]);
  const args = tokens.slice(1);
  if (name === "VAR") {
    return mutations.commandVar(store, history, args);
  }
  if (name === "ADD") {
    return mutations.commandAdd(store, history, args);
  }
  if (name === "DEL") {
    return mutations.commandDel(store, history, args);
  }
  if (name === "UNDO") {
    return mutations.commandUndo(store, history, args);
  }
  if (name === "LIST") {
    return query.queryList(store, args);
  }
  if (name === "RANGE") {
    return query.queryRange(store, args);
  }
  if (name === "RANK") {
    return ranking.commandRank(store, args);
  }
  if (name === "CORR") {
    return analytics.commandCorr(store, args);
  }
  if (name === "STATS") {
    if (args.length !== 0) {
      return ["ERR SYNTAX"];
    }
    return analytics.commandStats(store, args);
  }
  if (name === "MATRIX") {
    if (args.length !== 0) {
      return ["ERR SYNTAX"];
    }
    return analytics.commandMatrix(store, args);
  }
  return ["ERR SYNTAX"];
}

function run(text) {
  const store = new Store();
  const history = new History();
  const lines = text.split("\n");
  for (let pos = 0; pos < lines.length; pos += 1) {
    const tokens = syntax.tokenize(lines[pos]);
    if (tokens.length === 0) {
      continue;
    }
    if (tokens.length === 1 && syntax.normalizeCommand(tokens[0]) === "QUIT") {
      break;
    }
    const output = dispatch(store, history, tokens);
    for (let inner = 0; inner < output.length; inner += 1) {
      process.stdout.write(output[inner] + "\n");
    }
  }
}

function main() {
  const text = fs.readFileSync(0, "utf8");
  run(text);
  return 0;
}

process.exitCode = main();
