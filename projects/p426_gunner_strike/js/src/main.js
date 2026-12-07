"use strict";

const fs = require("fs");

const analytics = require("./analytics");
const history = require("./history");
const mutations = require("./mutations");
const parser = require("./parser");
const query = require("./query");
const ranking = require("./ranking");
const store = require("./store");

function dispatch(state, tokens) {
  const command = tokens[0];
  const args = tokens.slice(1);
  if (command === "INIT") {
    return mutations.doInit(state, args);
  }
  if (command === "SPAWN") {
    return mutations.doSpawn(state, args);
  }
  if (command === "FIRE") {
    return mutations.doFire(state, args);
  }
  if (command === "MOVE") {
    return mutations.doMove(state, args);
  }
  if (command === "UPGRADE") {
    return mutations.doUpgrade(state, args);
  }
  if (command === "UNDO") {
    if (args.length !== 0) {
      return "ERR ARG";
    }
    return history.undo(state);
  }
  if (command === "STATE") {
    if (args.length !== 0) {
      return "ERR ARG";
    }
    return query.stateLine(state);
  }
  if (command === "RANK") {
    return ranking.rankCommand(state, args);
  }
  if (command === "STATS") {
    if (args.length !== 0) {
      return "ERR ARG";
    }
    return analytics.statsLine(state);
  }
  return "ERR CMD";
}

function run(text) {
  const state = store.newState();
  const lines = text.split("\n");
  for (let i = 0; i < lines.length; i += 1) {
    const tokens = parser.tokenize(lines[i]);
    if (tokens.length === 0) {
      continue;
    }
    if (tokens[0] === "QUIT") {
      break;
    }
    const output = dispatch(state, tokens);
    if (output !== null) {
      process.stdout.write(output + "\n");
    }
  }
  return 0;
}

function main() {
  const text = fs.readFileSync(0, "utf8");
  return run(text);
}

main();

module.exports = { dispatch, run };
