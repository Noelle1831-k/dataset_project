"use strict";

const fs = require("fs");
const parser = require("./parser");
const store = require("./store");
const mutations = require("./mutations");
const history = require("./history");
const query = require("./query");
const analytics = require("./analytics");

function dispatch(state, tokens) {
  const command = tokens[0];
  if (command === "CREATE") {
    return mutations.cmdCreate(state, tokens);
  }
  if (command === "ADD") {
    return mutations.cmdAdd(state, tokens);
  }
  if (command === "FILTER") {
    return mutations.cmdFilter(state, tokens);
  }
  if (command === "REMOVE") {
    return mutations.cmdRemove(state, tokens);
  }
  if (command === "EXPORT") {
    return analytics.cmdExport(state, tokens);
  }
  if (command === "QUERY") {
    return query.runQuery(state, tokens);
  }
  if (command === "UNDO") {
    return history.undoCommand(state, tokens);
  }
  return "ERR SYNTAX";
}

function run() {
  const state = store.newState();
  const input = fs.readFileSync(0, "utf8");
  const output = [];
  for (const raw of input.split("\n")) {
    const line = raw.trim();
    if (line.length === 0) {
      continue;
    }
    const tokens = parser.splitLine(line);
    if (tokens[0] === "QUIT") {
      if (tokens.length !== 1) {
        output.push("ERR SYNTAX");
        continue;
      }
      output.push("BYE");
      break;
    }
    output.push(dispatch(state, tokens));
  }
  if (output.length > 0) {
    process.stdout.write(output.join("\n") + "\n");
  }
}

if (require.main === module) {
  run();
}

module.exports = { dispatch, run };
