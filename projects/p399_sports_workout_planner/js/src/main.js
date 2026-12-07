"use strict";

const fs = require("fs");
const parser = require("./parser");
const store = require("./store");
const mutations = require("./mutations");
const history = require("./history");
const query = require("./query");

function dispatch(state, tokens) {
  const command = tokens[0];
  if (command === "INIT") {
    return [mutations.initPlanner(state, tokens)];
  }
  if (command === "ADD") {
    return [mutations.addExercise(state, tokens)];
  }
  if (command === "UPDATE") {
    return [mutations.updateExercise(state, tokens)];
  }
  if (command === "REMOVE") {
    return [mutations.removeExercise(state, tokens)];
  }
  if (command === "LOG") {
    return [mutations.logSession(state, tokens)];
  }
  if (command === "UNDO") {
    if (!state.ready) {
      return ["ERR NO_INIT"];
    }
    if (tokens.length !== 1) {
      return ["ERR SYNTAX"];
    }
    const undone = history.undo(state);
    if (undone === null) {
      return ["ERR NO_UNDO"];
    }
    return ["OK UNDO " + undone.kind + " " + undone.id];
  }
  if (command === "QUERY") {
    return query.execute(state, tokens);
  }
  return ["ERR UNKNOWN"];
}

function run() {
  const source = fs.readFileSync(0, "utf8");
  const rows = source.split(/\r?\n/);
  const state = store.blankState();
  for (let index = 0; index < rows.length; index += 1) {
    const tokens = parser.splitLine(rows[index]);
    if (tokens.length === 0) {
      continue;
    }
    if (tokens[0] === "QUIT") {
      if (tokens.length === 1) {
        return 0;
      }
      console.log("ERR SYNTAX");
      continue;
    }
    const output = dispatch(state, tokens);
    for (let lineIndex = 0; lineIndex < output.length; lineIndex += 1) {
      console.log(output[lineIndex]);
    }
  }
  return 0;
}

run();
