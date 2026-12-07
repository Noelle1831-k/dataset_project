"use strict";

const fs = require("fs");

const { parseInteger, tokenize, validRole } = require("./parser");
const { Store } = require("./store");
const { History } = require("./history");
const { addClass, updateClass, pick, drop } = require("./mutations");
const { queryRole } = require("./query");
const { rank } = require("./ranking");
const { evaluate, stats } = require("./analytics");

const DEFAULT_CAP = 4;

function handleInit(store, history, args) {
  if (args.length > 1) {
    return "ERR SYNTAX";
  }
  let cap = DEFAULT_CAP;
  if (args.length === 1) {
    const value = parseInteger(args[0]);
    if (value === null) {
      return "ERR ARG";
    }
    if (value < 1 || value > 12) {
      return "ERR RANGE";
    }
    cap = value;
  }
  store.reset(cap);
  history.clear();
  return `OK INIT cap=${cap}`;
}

function dispatch(store, history, line) {
  const tokens = tokenize(line);
  if (tokens === null) {
    return null;
  }
  const command = tokens[0].toUpperCase();
  const args = tokens.slice(1);
  if (command === "QUIT") {
    return "QUIT";
  }
  if (command === "INIT") {
    return handleInit(store, history, args);
  }
  if (command === "ADDCLASS") {
    return addClass(store, args);
  }
  if (command === "UPDATE") {
    return updateClass(store, history, args);
  }
  if (command === "PICK") {
    return pick(store, history, args);
  }
  if (command === "DROP") {
    return drop(store, history, args);
  }
  if (command === "UNDO") {
    if (args.length !== 0) {
      return "ERR SYNTAX";
    }
    return history.undo(store);
  }
  if (command === "EVAL") {
    if (args.length !== 0) {
      return "ERR SYNTAX";
    }
    return evaluate(store);
  }
  if (command === "QUERY") {
    if (args.length !== 1) {
      return "ERR SYNTAX";
    }
    const role = validRole(args[0]);
    if (role === null) {
      return "ERR ROLE";
    }
    return queryRole(store, role).join("\n");
  }
  if (command === "RANK") {
    if (args.length !== 1) {
      return "ERR SYNTAX";
    }
    const k = parseInteger(args[0]);
    if (k === null) {
      return "ERR ARG";
    }
    if (k < 1) {
      return "ERR RANGE";
    }
    return rank(store, k).join("\n");
  }
  if (command === "STATS") {
    if (args.length !== 0) {
      return "ERR SYNTAX";
    }
    return stats(store);
  }
  return "ERR UNKNOWN";
}

function runStream(store, history, lines) {
  for (const line of lines) {
    const result = dispatch(store, history, line);
    if (result === null) {
      continue;
    }
    if (result === "QUIT") {
      break;
    }
    console.log(result);
  }
}

function main() {
  const data = fs.readFileSync(0, "utf8");
  runStream(new Store(DEFAULT_CAP), new History(), data.split(/\r?\n/));
}

main();
