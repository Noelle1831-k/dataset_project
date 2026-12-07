"use strict";

const fs = require("fs");
const { fail, tokenize, parseInteger } = require("./parser");
const { newState } = require("./store");
const { initGame, recruit, moveUnit, engage } = require("./mutations");
const { undo } = require("./history");
const { runQuery } = require("./query");
const { runTop } = require("./ranking");
const { runStats } = require("./analytics");

function dispatch(state, tokens) {
  const command = tokens[0];
  const args = tokens.slice(1);
  if (command === "INIT") {
    return initGame(state, args);
  }
  if (command === "RECRUIT") {
    return recruit(state, args);
  }
  if (command === "MOVE") {
    return moveUnit(state, args);
  }
  if (command === "ENGAGE") {
    return engage(state, args);
  }
  if (command === "UNDO") {
    if (args.length > 1) {
      return fail("E_ARGS");
    }
    let count = 1;
    if (args.length === 1) {
      count = parseInteger(args[0], 1, 100);
      if (count === null) {
        return fail("E_ARGS");
      }
    }
    return undo(state, count);
  }
  if (command === "QUERY") {
    return runQuery(state, args);
  }
  if (command === "STATS") {
    return runStats(state, args);
  }
  if (command === "TOP") {
    return runTop(state, args);
  }
  return fail("E_CMD");
}

function main() {
  const state = newState();
  const input = fs.readFileSync(0, "utf8");
  const lines = input.split(/\r?\n/);
  for (const line of lines) {
    const tokens = tokenize(line);
    if (tokens.length === 0) {
      continue;
    }
    if (tokens[0] === "QUIT") {
      if (tokens.length !== 1) {
        process.stdout.write(fail("E_ARGS") + "\n");
        continue;
      }
      break;
    }
    let result;
    try {
      result = dispatch(state, tokens);
    } catch (error) {
      result = fail("E_ARGS");
    }
    if (result) {
      process.stdout.write(result + "\n");
    }
  }
  return 0;
}

process.exitCode = main();
