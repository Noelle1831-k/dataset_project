"use strict";

const fs = require("fs");
const { cmdStats } = require("./analytics");
const { History } = require("./history");
const { cmdAdd, cmdDelete, cmdUpdate } = require("./mutations");
const { tokenize } = require("./parser");
const { cmdList } = require("./query");
const { cmdRank } = require("./ranking");
const { Store } = require("./store");

function executeLine(store, history, line) {
  const tokens = tokenize(line);
  if (tokens.length === 0) {
    return false;
  }
  const command = tokens[0];
  const args = tokens.slice(1);
  if (command === "QUIT") {
    if (args.length === 0) {
      return true;
    }
    console.log("ERR ARG");
  } else if (command === "ADD") {
    cmdAdd(store, history, args);
  } else if (command === "UPDATE") {
    cmdUpdate(store, history, args);
  } else if (command === "DEL") {
    cmdDelete(store, history, args);
  } else if (command === "LIST") {
    cmdList(store, args);
  } else if (command === "RANK") {
    cmdRank(store, args);
  } else if (command === "STATS") {
    cmdStats(store, args);
  } else if (command === "UNDO") {
    if (args.length !== 0) {
      console.log("ERR ARG");
    } else {
      const undone = history.undo(store);
      if (undone === null) {
        console.log("ERR EMPTY");
      } else {
        console.log("OK UNDO " + undone);
      }
    }
  } else {
    console.log("ERR CMD");
  }
  return false;
}

function main() {
  const input = fs.readFileSync(0, "utf8");
  const lines = input.split(/\r?\n/);
  const store = new Store();
  const history = new History();
  for (const line of lines) {
    if (executeLine(store, history, line)) {
      return 0;
    }
  }
  return 0;
}

process.exitCode = main();
