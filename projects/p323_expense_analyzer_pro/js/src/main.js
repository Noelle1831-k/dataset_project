"use strict";

// Command router and stdin-to-stdout execution loop.

const fs = require("fs");
const { tokenize } = require("./parser");
const { Store } = require("./store");
const mutations = require("./mutations");
const query = require("./query");
const ranking = require("./ranking");
const analytics = require("./analytics");

function dispatch(store, tokens) {
  const command = tokens[0].toUpperCase();
  const args = tokens.slice(1);
  if (command === "ADD") {
    return [mutations.cmdAdd(store, args)];
  }
  if (command === "UPDATE") {
    return [mutations.cmdUpdate(store, args)];
  }
  if (command === "DEL") {
    return [mutations.cmdDel(store, args)];
  }
  if (command === "BUDGET") {
    return [mutations.cmdBudget(store, args)];
  }
  if (command === "LIST") {
    return query.cmdList(store, args);
  }
  if (command === "RANK") {
    return ranking.cmdRank(store, args);
  }
  if (command === "REPORT") {
    if (args.length !== 0) {
      return ["ERR ARG_COUNT"];
    }
    return analytics.cmdReport(store);
  }
  if (command === "UNDO") {
    return [mutations.cmdUndo(store, args)];
  }
  return ["ERR UNKNOWN " + command];
}

function run(text) {
  const store = new Store();
  const lines = text.split("\n");
  for (const raw of lines) {
    const line = raw.trim();
    if (line.length === 0) {
      continue;
    }
    const tokens = tokenize(line);
    if (tokens[0].toUpperCase() === "QUIT") {
      break;
    }
    const outputs = dispatch(store, tokens);
    for (const out of outputs) {
      console.log(out);
    }
  }
}

function main() {
  const text = fs.readFileSync(0, "utf8");
  run(text);
}

main();
