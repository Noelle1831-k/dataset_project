"use strict";

const fs = require("fs");

const analytics = require("./analytics");
const mutations = require("./mutations");
const parser = require("./parser");
const query = require("./query");
const store = require("./store");

function dispatch(state, line) {
  const tokens = parser.tokenize(line);
  if (tokens.length === 0) {
    return [];
  }
  const head = tokens[0].toUpperCase();
  if (head === "QUIT") {
    return null;
  }
  if (head === "INIT") {
    return mutations.cmdInit(state, tokens);
  }
  if (head === "SIGN") {
    return mutations.cmdSign(state, tokens);
  }
  if (head === "TRAIN") {
    return mutations.cmdTrain(state, tokens);
  }
  if (head === "RELEASE") {
    return mutations.cmdRelease(state, tokens);
  }
  if (head === "MATCH") {
    return mutations.cmdMatch(state, tokens);
  }
  if (head === "UNDO") {
    return mutations.cmdUndo(state, tokens);
  }
  if (head === "QUERY") {
    return query.cmdQuery(state, tokens);
  }
  if (head === "STATS") {
    return analytics.cmdStats(state, tokens);
  }
  if (head === "STATE") {
    return query.cmdState(state, tokens);
  }
  return ["ERR CMD"];
}

function run(text) {
  const state = store.newState(0, 0);
  const output = [];
  const lines = text.split("\n");
  for (const line of lines) {
    const result = dispatch(state, line);
    if (result === null) {
      break;
    }
    for (const row of result) {
      output.push(row);
    }
  }
  return output;
}

function main() {
  const input = fs.readFileSync(0, "utf8");
  const output = run(input);
  if (output.length > 0) {
    process.stdout.write(output.join("\n") + "\n");
  }
}

main();
