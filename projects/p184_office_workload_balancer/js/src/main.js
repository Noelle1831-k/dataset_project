"use strict";

const fs = require("fs");
const analytics = require("./analytics");
const history = require("./history");
const mutations = require("./mutations");
const query = require("./query");
const ranking = require("./ranking");
const parser = require("./parser");
const store = require("./store");

function dispatch(state, line) {
  const tokens = parser.splitLine(line);
  if (tokens.length === 0) {
    return [];
  }
  const command = tokens[0].toUpperCase();
  const args = tokens.slice(1);
  if (command === "QUIT") {
    return null;
  }
  if (command === "ADD") {
    return mutations.cmdAdd(state, args);
  }
  if (command === "TASK") {
    return mutations.cmdTask(state, args);
  }
  if (command === "SET") {
    return mutations.cmdSet(state, args);
  }
  if (command === "AUTO") {
    return mutations.cmdAuto(state, args);
  }
  if (command === "DONE") {
    return mutations.cmdDone(state, args);
  }
  if (command === "DELETE") {
    return mutations.cmdDelete(state, args);
  }
  if (command === "LIST") {
    return query.cmdList(state, args);
  }
  if (command === "TOP") {
    return ranking.cmdTop(state, args);
  }
  if (command === "STATS") {
    return analytics.cmdStats(state, args);
  }
  if (command === "UNDO") {
    if (args.length !== 0) {
      return ["ERR SYNTAX"];
    }
    return history.undoLast(state);
  }
  return ["ERR UNKNOWN"];
}

function runInput(text) {
  const state = store.makeStore();
  const output = [];
  const lines = text.split(/\r?\n/);
  for (const line of lines) {
    const responses = dispatch(state, line);
    if (responses === null) {
      break;
    }
    for (const response of responses) {
      output.push(response);
    }
  }
  if (output.length > 0) {
    process.stdout.write(output.join("\n") + "\n");
  }
}

function main() {
  const input = fs.readFileSync(0, "utf8");
  runInput(input);
  return 0;
}

if (require.main === module) {
  process.exitCode = main();
}

module.exports = { dispatch, runInput, main };
