"use strict";

const fs = require("fs");

const { cmdStats } = require("./analytics");
const { cmdUndo, takeSnapshot } = require("./history");
const { cmdInit, cmdOffer, cmdPlace } = require("./mutations");
const { readCommand } = require("./parser");
const { cmdCell, cmdState } = require("./query");
const { cmdScores } = require("./ranking");
const { newState } = require("./store");

function dispatch(state, command, args) {
  if (command === "INIT") {
    return cmdInit(state, args);
  }
  if (command === "OFFER") {
    return cmdOffer(state, args);
  }
  if (command === "PLACE") {
    return cmdPlace(state, args, takeSnapshot);
  }
  if (command === "UNDO") {
    return cmdUndo(state, args);
  }
  if (command === "STATE") {
    return cmdState(state, args);
  }
  if (command === "CELL") {
    return cmdCell(state, args);
  }
  if (command === "SCORES") {
    return cmdScores(state, args);
  }
  if (command === "STATS") {
    return cmdStats(state, args);
  }
  return ["ERR BAD_CMD"];
}

function runStream(text, state) {
  const lines = text.split("\n");
  for (const line of lines) {
    const parsed = readCommand(line);
    if (parsed.command === null) {
      continue;
    }
    if (parsed.command === "QUIT") {
      break;
    }
    const out = dispatch(state, parsed.command, parsed.args);
    for (const text2 of out) {
      console.log(text2);
    }
  }
  return 0;
}

function main() {
  const state = newState();
  const input = fs.readFileSync(0, "utf8");
  return runStream(input, state);
}

process.exitCode = main();
