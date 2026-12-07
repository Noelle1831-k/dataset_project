"use strict";

const fs = require("fs");

const { splitTokens, parseInteger, MAX_HISTORY } = require("./parser");
const { Store } = require("./store");
const { History } = require("./history");
const mutations = require("./mutations");
const query = require("./query");
const ranking = require("./ranking");
const analytics = require("./analytics");

function cmdUndo(store, history, tokens) {
  if (tokens.length > 2) {
    return "ERR ARG";
  }
  let steps = 1;
  if (tokens.length === 2) {
    const value = parseInteger(tokens[1]);
    if (value === null) {
      return "ERR ARG";
    }
    if (value < 1 || value > MAX_HISTORY) {
      return "ERR ARG";
    }
    steps = value;
  }
  if (history.depth() < steps) {
    return "ERR UNDO";
  }
  const done = history.undo(steps, store);
  return "OK UNDO " + String(done);
}

function dispatch(store, history, tokens) {
  const verb = tokens[0].toUpperCase();
  switch (verb) {
    case "DEFINE":
      return mutations.cmdDefine(store, history, tokens);
    case "UPDATE":
      return mutations.cmdUpdate(store, history, tokens);
    case "DELETE":
      return mutations.cmdDelete(store, history, tokens);
    case "UNDO":
      return cmdUndo(store, history, tokens);
    case "NOTES":
      return query.cmdNotes(store, tokens);
    case "RANK":
      return ranking.cmdRank(store, tokens);
    case "STATS":
      return analytics.cmdStats(store, tokens);
    default:
      return "ERR CMD";
  }
}

function main() {
  const store = new Store();
  const history = new History();
  const input = fs.readFileSync(0, "utf8");
  const lines = input.split("\n");
  const output = [];
  for (const line of lines) {
    const tokens = splitTokens(line);
    if (tokens.length === 0) {
      continue;
    }
    if (tokens[0].toUpperCase() === "QUIT") {
      break;
    }
    output.push(dispatch(store, history, tokens));
  }
  if (output.length > 0) {
    process.stdout.write(output.join("\n") + "\n");
  }
  return 0;
}

process.exitCode = main();
