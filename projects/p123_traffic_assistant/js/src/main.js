"use strict";

const fs = require("fs");
const { parseCommand } = require("./parser");
const { initState } = require("./store");
const {
  commandRoad, commandFlow, commandAccident, commandQuality, commandDel
} = require("./mutations");
const { undoLast } = require("./history");
const { commandRoute, commandList } = require("./query");
const { commandTop } = require("./ranking");
const { commandStats } = require("./analytics");

function dispatch(state, command, args) {
  if (command === "ROAD") {
    return commandRoad(state, args);
  }
  if (command === "FLOW") {
    return commandFlow(state, args);
  }
  if (command === "ACCIDENT") {
    return commandAccident(state, args);
  }
  if (command === "QUALITY") {
    return commandQuality(state, args);
  }
  if (command === "DEL") {
    return commandDel(state, args);
  }
  if (command === "ROUTE") {
    return commandRoute(state, args);
  }
  if (command === "TOP") {
    return commandTop(state, args);
  }
  if (command === "LIST") {
    return commandList(state, args);
  }
  if (command === "STATS") {
    return commandStats(state, args);
  }
  if (command === "UNDO") {
    if (args.length > 0) {
      return ["ERR ARGS"];
    }
    return [undoLast(state)];
  }
  return ["ERR CMD"];
}

function run() {
  const input = fs.readFileSync(0, "utf8");
  const state = initState();
  const output = [];
  const lines = input.split(/\r?\n/);
  for (const line of lines) {
    const parsed = parseCommand(line);
    if (parsed === null) {
      continue;
    }
    if (parsed.command === "QUIT") {
      break;
    }
    let result = null;
    try {
      result = dispatch(state, parsed.command, parsed.args);
    } catch (error) {
      result = ["ERR CMD"];
    }
    for (const row of result) {
      output.push(row);
    }
  }
  if (output.length > 0) {
    process.stdout.write(output.join("\n") + "\n");
  }
}

run();
