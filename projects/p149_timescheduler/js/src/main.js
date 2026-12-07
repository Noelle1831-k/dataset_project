"use strict";

const fs = require("fs");
const analytics = require("./analytics");
const history = require("./history");
const mutations = require("./mutations");
const parser = require("./parser");
const ranking = require("./ranking");
const store = require("./store");

function undoCommand(state, tokens) {
  if (tokens.length !== 1) {
    return ["ERR ARG"];
  }
  const command = history.undo(state);
  if (command === null) {
    return ["ERR EMPTY"];
  }
  return ["OK UNDO " + command];
}

function dispatch(state, line) {
  const tokens = parser.tokenize(line);
  if (tokens.length === 0) {
    return [];
  }
  const command = tokens[0];
  if (command === "ADD") {
    return mutations.addTask(state, tokens);
  }
  if (command === "UPDATE") {
    return mutations.updateTask(state, tokens);
  }
  if (command === "DELETE") {
    return mutations.deleteTask(state, tokens);
  }
  if (command === "COMPLETE") {
    return mutations.completeTask(state, tokens);
  }
  if (command === "PLAN") {
    return mutations.planDay(state, tokens);
  }
  if (command === "RANK") {
    return ranking.rankCommand(state, tokens);
  }
  if (command === "STATS") {
    return analytics.statsCommand(state, tokens);
  }
  if (command === "UNDO") {
    return undoCommand(state, tokens);
  }
  if (command === "QUIT") {
    if (tokens.length !== 1) {
      return ["ERR ARG"];
    }
    return null;
  }
  return ["ERR UNKNOWN_CMD"];
}

function run() {
  const state = store.createState();
  const input = fs.readFileSync(0, "utf8");
  const lines = input.split("\n");
  for (let index = 0; index < lines.length; index += 1) {
    let output;
    try {
      output = dispatch(state, lines[index]);
    } catch (error) {
      output = ["ERR INTERNAL"];
    }
    if (output === null) {
      return 0;
    }
    for (let out = 0; out < output.length; out += 1) {
      console.log(output[out]);
    }
  }
  return 0;
}

run();
