"use strict";

const fs = require("fs");
const parser = require("./parser");
const storeLib = require("./store");
const mutations = require("./mutations");
const history = require("./history");
const query = require("./query");
const ranking = require("./ranking");
const analytics = require("./analytics");

const ERR_SYNTAX = "ERR SYNTAX";
const ERR_ARG = "ERR ARG";
const ERR_RANGE = "ERR RANGE";
const ERR_UNKNOWN = "ERR UNKNOWN";

function dispatch(store, tokens) {
  const command = tokens[0].toUpperCase();
  const args = tokens.slice(1);
  if (command === "ADD") {
    return mutations.addItem(store, args);
  }
  if (command === "SET") {
    return mutations.setItem(store, args);
  }
  if (command === "DEL") {
    return mutations.delItem(store, args);
  }
  if (command === "UNDO") {
    if (args.length > 0) {
      return [ERR_SYNTAX];
    }
    return history.undo(store);
  }
  if (command === "QUERY") {
    if (args.length < 2 || args.length > 3) {
      return [ERR_SYNTAX];
    }
    const low = parser.parseIntStrict(args[0]);
    const high = parser.parseIntStrict(args[1]);
    const minSat = args.length === 3 ? parser.parseIntStrict(args[2]) : 0;
    if (minSat === null) {
      return [ERR_ARG];
    }
    const bounds = query.validateRange(low, high, minSat);
    if (bounds === null) {
      if (low === null || high === null) {
        return [ERR_ARG];
      }
      return [ERR_RANGE];
    }
    return query.runQuery(store, bounds[0], bounds[1], bounds[2]);
  }
  if (command === "RANK") {
    if (args.length !== 1) {
      return [ERR_SYNTAX];
    }
    const limit = ranking.validateLimit(args[0]);
    if (parser.parseIntStrict(args[0]) === null) {
      return [ERR_ARG];
    }
    if (limit === null) {
      return [ERR_RANGE];
    }
    return ranking.rankItems(store, limit);
  }
  if (command === "STATS") {
    if (args.length > 0) {
      return [ERR_SYNTAX];
    }
    return analytics.collectStats(store);
  }
  return [ERR_UNKNOWN];
}

function runStream(text) {
  const store = storeLib.createStore();
  const lines = text.split("\n");
  for (let i = 0; i < lines.length; i += 1) {
    const tokens = parser.splitLine(lines[i]);
    if (tokens.length === 0) {
      continue;
    }
    if (tokens[0].toUpperCase() === "QUIT") {
      break;
    }
    const output = dispatch(store, tokens);
    for (let j = 0; j < output.length; j += 1) {
      console.log(output[j]);
    }
  }
}

function main() {
  const text = fs.readFileSync(0, "utf8");
  runStream(text);
}

if (require.main === module) {
  main();
}

module.exports = { dispatch, runStream };
