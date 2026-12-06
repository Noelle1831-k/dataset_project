"use strict";

const fs = require("fs");
const { tokenize } = require("./parser");
const { State } = require("./store");
const mutations = require("./mutations");
const { undo } = require("./history");
const { cmdQuery, cmdFind } = require("./query");
const { cmdTop } = require("./ranking");
const { cmdStats } = require("./analytics");

function dispatch(state, parts) {
  const command = parts[0];
  if (command === "ADD_SITE") {
    return mutations.cmdAddSite(state, parts);
  }
  if (command === "ADD_TRIP") {
    return mutations.cmdAddTrip(state, parts);
  }
  if (command === "PLAN") {
    return mutations.cmdPlan(state, parts);
  }
  if (command === "UNPLAN") {
    return mutations.cmdUnplan(state, parts);
  }
  if (command === "RATE") {
    return mutations.cmdRate(state, parts);
  }
  if (command === "UNDO") {
    if (parts.length !== 1) {
      return "ERR SYNTAX";
    }
    return undo(state);
  }
  if (command === "QUERY") {
    return cmdQuery(state, parts);
  }
  if (command === "FIND") {
    return cmdFind(state, parts);
  }
  if (command === "TOP") {
    return cmdTop(state, parts);
  }
  if (command === "STATS") {
    return cmdStats(state, parts);
  }
  return "ERR UNKNOWN";
}

function run(lines, state) {
  const output = [];
  for (const line of lines) {
    const parts = tokenize(line);
    if (parts.length === 0) {
      continue;
    }
    if (parts[0] === "QUIT") {
      if (parts.length !== 1) {
        output.push("ERR SYNTAX");
        continue;
      }
      break;
    }
    output.push(dispatch(state, parts));
  }
  return output;
}

function main() {
  const state = new State();
  const text = fs.readFileSync(0, "utf8");
  const lines = text.split("\n");
  for (const line of run(lines, state)) {
    console.log(line);
  }
  return 0;
}

main();
