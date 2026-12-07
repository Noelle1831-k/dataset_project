"use strict";

const fs = require("fs");
const { splitLine } = require("./parser");
const { initState } = require("./store");
const { addShape, deleteShape, updateShape } = require("./mutations");
const { undoState } = require("./history");
const { listCommand } = require("./query");
const { topCommand } = require("./ranking");
const { statsCommand } = require("./analytics");

function executeLine(state, line) {
  const parsed = splitLine(line);
  if (parsed === null) {
    return [];
  }
  const command = parsed.command;
  const args = parsed.args;
  if (command === "ADD") {
    return [addShape(state, args)];
  }
  if (command === "SET") {
    return [updateShape(state, args)];
  }
  if (command === "DEL") {
    return [deleteShape(state, args)];
  }
  if (command === "UNDO") {
    return args.length === 0 ? [undoState(state)] : ["ERR SYNTAX"];
  }
  if (command === "LIST") {
    return listCommand(state, args);
  }
  if (command === "TOP") {
    return topCommand(state, args);
  }
  if (command === "STATS") {
    return [statsCommand(state, args)];
  }
  return ["ERR UNKNOWN"];
}

function run(input) {
  const state = initState();
  const lines = input.split(/\r?\n/);
  for (const line of lines) {
    const parsed = splitLine(line);
    if (parsed === null) {
      continue;
    }
    if (parsed.command === "QUIT") {
      break;
    }
    const output = executeLine(state, line);
    for (const row of output) {
      console.log(row);
    }
  }
}

function main() {
  const input = fs.readFileSync(0, "utf8");
  run(input);
}

main();
