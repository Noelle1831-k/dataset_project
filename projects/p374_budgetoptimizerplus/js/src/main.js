"use strict";

const fs = require("fs");
const { splitLine } = require("./parser");
const { State } = require("./store");
const { History } = require("./history");
const { cmdSetup, cmdAdd, cmdUpd, cmdDel, cmdBudget, cmdGoal, cmdSave, cmdUndo } = require("./mutations");
const { reportList } = require("./query");
const { reportRank } = require("./ranking");
const { reportStats, reportGoals, reportRec } = require("./analytics");

function dispatchReport(state, args) {
  if (!state.initialized) {
    return ["ERR NOINIT"];
  }
  if (args.length === 0) {
    return ["ERR ARGS"];
  }
  const mode = args[0];
  const rest = args.slice(1);
  if (mode === "LIST") {
    return reportList(state, rest);
  }
  if (mode === "RANK") {
    return reportRank(state, rest);
  }
  if (mode === "STATS") {
    if (rest.length !== 0) {
      return ["ERR ARGS"];
    }
    return reportStats(state);
  }
  if (mode === "GOALS") {
    if (rest.length !== 0) {
      return ["ERR ARGS"];
    }
    return reportGoals(state);
  }
  if (mode === "REC") {
    if (rest.length !== 0) {
      return ["ERR ARGS"];
    }
    return reportRec(state);
  }
  return ["ERR MODE"];
}

function dispatch(state, history, tokens) {
  const verb = tokens[0];
  const args = tokens.slice(1);
  if (verb === "SETUP") {
    return cmdSetup(state, args);
  }
  if (verb === "ADD") {
    return cmdAdd(state, history, args);
  }
  if (verb === "UPD") {
    return cmdUpd(state, history, args);
  }
  if (verb === "DEL") {
    return cmdDel(state, history, args);
  }
  if (verb === "BUDGET") {
    return cmdBudget(state, history, args);
  }
  if (verb === "GOAL") {
    return cmdGoal(state, history, args);
  }
  if (verb === "SAVE") {
    return cmdSave(state, history, args);
  }
  if (verb === "UNDO") {
    return cmdUndo(state, history, args);
  }
  if (verb === "REPORT") {
    return dispatchReport(state, args);
  }
  return ["ERR UNKNOWN"];
}

function main() {
  const state = new State();
  const history = new History();
  const data = fs.readFileSync(0, "utf8");
  const rawLines = data.split("\n");
  const output = [];
  for (const rawLine of rawLines) {
    const tokens = splitLine(rawLine);
    if (tokens.length === 0) {
      continue;
    }
    if (tokens[0] === "QUIT") {
      break;
    }
    const result = dispatch(state, history, tokens);
    for (const line of result) {
      output.push(line);
    }
  }
  if (output.length > 0) {
    process.stdout.write(output.join("\n") + "\n");
  }
}

main();
