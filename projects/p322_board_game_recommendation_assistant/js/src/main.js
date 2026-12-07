"use strict";

const fs = require("fs");

const parser = require("./parser");
const storeModule = require("./store");
const mutations = require("./mutations");
const history = require("./history");
const query = require("./query");
const ranking = require("./ranking");
const analytics = require("./analytics");

const EXIT_COMMANDS = ["QUIT", "EOF"];

function dispatch(state, tokens) {
  const command = tokens[0];
  if (EXIT_COMMANDS.indexOf(command) >= 0) {
    return null;
  }
  if (command === "ADD") {
    return mutations.cmdAdd(state, tokens);
  }
  if (command === "PREF") {
    return mutations.cmdPref(state, tokens);
  }
  if (command === "UPDATE") {
    return mutations.cmdUpdate(state, tokens);
  }
  if (command === "DEL") {
    return mutations.cmdDel(state, tokens);
  }
  if (command === "UNDO") {
    if (tokens.length !== 1) {
      return ["ERR BAD_ARGS"];
    }
    return history.cmdUndo(state);
  }
  if (command === "REC") {
    return ranking.cmdRec(state, tokens);
  }
  if (command === "SEARCH") {
    return query.cmdSearch(state, tokens);
  }
  if (command === "STATS") {
    if (tokens.length !== 1) {
      return ["ERR BAD_ARGS"];
    }
    return analytics.cmdStats(state);
  }
  return ["ERR BAD_CMD"];
}

function run(input) {
  const state = storeModule.newStore();
  const output = [];
  const lines = input.split("\n");
  for (const raw of lines) {
    const line = raw.trim();
    if (line === "") {
      continue;
    }
    const tokens = parser.tokenize(line);
    if (tokens.length === 0) {
      continue;
    }
    const result = dispatch(state, tokens);
    if (result === null) {
      break;
    }
    for (const entry of result) {
      output.push(entry);
    }
  }
  if (output.length > 0) {
    process.stdout.write(output.join("\n") + "\n");
  }
}

function main() {
  const input = fs.readFileSync(0, "utf8");
  run(input);
  return 0;
}

if (require.main === module) {
  process.exitCode = main();
}

module.exports = { dispatch, run, main };
