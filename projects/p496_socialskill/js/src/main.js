"use strict";

const fs = require("fs");
const { tokenize, upperCmd } = require("./parser");
const { State } = require("./store");
const { cmdUser, cmdExercise, cmdLog, cmdGoal } = require("./mutations");
const { undoLast } = require("./history");
const { queryCommand } = require("./query");
const { rankCommand } = require("./ranking");

function dispatch(state, stack, tokens) {
  const cmd = upperCmd(tokens[0]);
  const args = tokens.slice(1);
  if (cmd === "USER") {
    return cmdUser(state, stack, args);
  }
  if (cmd === "EXERCISE") {
    return cmdExercise(state, stack, args);
  }
  if (cmd === "LOG") {
    return cmdLog(state, stack, args);
  }
  if (cmd === "GOAL") {
    return cmdGoal(state, stack, args);
  }
  if (cmd === "QUERY") {
    return queryCommand(state, args);
  }
  if (cmd === "RANK") {
    return rankCommand(state, args);
  }
  if (cmd === "UNDO") {
    const kind = undoLast(state, stack);
    if (kind === null) {
      return ["ERR EMPTY"];
    }
    return ["UNDO " + kind];
  }
  return ["ERR CMD"];
}

function run(text) {
  const state = new State();
  const stack = [];
  const out = [];
  const lines = text.split("\n");
  for (let i = 0; i < lines.length; i++) {
    const tokens = tokenize(lines[i]);
    if (tokens.length === 0) {
      continue;
    }
    if (upperCmd(tokens[0]) === "QUIT") {
      break;
    }
    const produced = dispatch(state, stack, tokens);
    for (let j = 0; j < produced.length; j++) {
      out.push(produced[j]);
    }
  }
  return out;
}

function main() {
  const text = fs.readFileSync(0, "utf8");
  const out = run(text);
  if (out.length > 0) {
    process.stdout.write(out.join("\n") + "\n");
  }
  return 0;
}

if (require.main === module) {
  process.exitCode = main();
}

module.exports = { dispatch, run, main };
