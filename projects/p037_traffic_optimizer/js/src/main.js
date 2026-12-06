"use strict";

const fs = require("fs");
const { cmdStats } = require("./analytics");
const { History } = require("./history");
const { applyUndo, cmdAdd, cmdDel, cmdUpdate } = require("./mutations");
const { parseLine } = require("./parser");
const { cmdList } = require("./query");
const { cmdAlt, cmdRoute } = require("./ranking");
const { Store } = require("./store");

function dispatch(store, history, command, args) {
  if (command === "ADD") {
    return cmdAdd(store, history, args);
  }
  if (command === "UPDATE") {
    return cmdUpdate(store, history, args);
  }
  if (command === "DEL") {
    return cmdDel(store, history, args);
  }
  if (command === "ROUTE") {
    return cmdRoute(store, args);
  }
  if (command === "ALT") {
    return cmdAlt(store, args);
  }
  if (command === "LIST") {
    return cmdList(store, args);
  }
  if (command === "STATS") {
    return cmdStats(store, args);
  }
  if (command === "UNDO") {
    if (args.length !== 0) {
      return "ERR ARGS";
    }
    return applyUndo(store, history);
  }
  return "ERR CMD";
}

function main() {
  const input = fs.readFileSync(0, "utf8");
  const store = new Store();
  const history = new History();
  const output = [];
  const lines = input.split("\n");
  for (let i = 0; i < lines.length; i += 1) {
    const parsed = parseLine(lines[i]);
    if (parsed === null) {
      continue;
    }
    if (parsed.command === "QUIT") {
      if (parsed.args.length !== 0) {
        output.push("ERR ARGS");
        continue;
      }
      break;
    }
    let answer;
    try {
      answer = dispatch(store, history, parsed.command, parsed.args);
    } catch (error) {
      answer = "ERR INTERNAL";
    }
    output.push(answer);
  }
  if (output.length > 0) {
    process.stdout.write(output.join("\n") + "\n");
  }
  return 0;
}

process.exitCode = main();
