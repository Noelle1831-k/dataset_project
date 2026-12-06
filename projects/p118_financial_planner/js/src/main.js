"use strict";
const fs = require("fs");
const analytics = require("./analytics");
const history = require("./history");
const mutations = require("./mutations");
const parser = require("./parser");
const query = require("./query");
const store = require("./store");

function dispatch(state, undoStack, tokens) {
  const command = tokens[0];
  const args = tokens.slice(1);
  if (command === "ADD") {
    return mutations.add(state, undoStack, args);
  }
  if (command === "UPDATE") {
    return mutations.update(state, undoStack, args);
  }
  if (command === "DEL") {
    return mutations.remove(state, undoStack, args);
  }
  if (command === "BUDGET") {
    return mutations.budget(state, undoStack, args);
  }
  if (command === "UNDO") {
    if (args.length !== 0) {
      return "ERR SYNTAX";
    }
    const left = undoStack.undo(state);
    return left === null ? "ERR NO_UNDO" : "OK UNDO " + left;
  }
  if (command === "QUERY") {
    return query.filter(state, args);
  }
  if (command === "REPORT") {
    return args.length !== 0 ? "ERR SYNTAX" : analytics.report(state);
  }
  return "ERR CMD";
}

function run() {
  const state = new store.Store();
  const undoStack = new history.History();
  const input = fs.readFileSync(0, "utf8");
  const lines = input.split(/\r?\n/);
  const output = [];
  for (const raw of lines) {
    const tokens = parser.tokenize(raw);
    if (tokens.length === 0) {
      continue;
    }
    if (tokens[0] === "QUIT") {
      break;
    }
    output.push(dispatch(state, undoStack, tokens));
  }
  if (output.length > 0) {
    process.stdout.write(output.join("\n") + "\n");
  }
}

run();
