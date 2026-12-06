"use strict";

const fs = require("fs");

const { AppError, tokenize } = require("./parser");
const { Store } = require("./store");
const { History } = require("./history");
const { add, update, remove, log, undo } = require("./mutations");
const { listLines, search } = require("./query");
const { top, plan } = require("./ranking");
const { stats } = require("./analytics");

function dispatch(store, history, tokens) {
  const command = tokens[0];
  const argv = tokens.slice(1);
  if (command === "ADD") {
    return [add(store, history, argv)];
  }
  if (command === "UPD") {
    return [update(store, history, argv)];
  }
  if (command === "DEL") {
    return [remove(store, history, argv)];
  }
  if (command === "LOG") {
    return [log(store, history, argv)];
  }
  if (command === "UNDO") {
    if (argv.length !== 0) {
      throw new AppError("ERR ARGS");
    }
    return [undo(store, history)];
  }
  if (command === "LIST") {
    if (argv.length !== 0) {
      throw new AppError("ERR ARGS");
    }
    return listLines(store);
  }
  if (command === "TOP") {
    return [top(store, argv)];
  }
  if (command === "SEARCH") {
    return [search(store, argv)];
  }
  if (command === "PLAN") {
    return [plan(store, argv)];
  }
  if (command === "STATS") {
    if (argv.length !== 0) {
      throw new AppError("ERR ARGS");
    }
    return [stats(store)];
  }
  throw new AppError("ERR SYNTAX");
}

function run(text) {
  const store = new Store();
  const history = new History();
  const output = [];
  const lines = text.split(/\r?\n/);
  for (const raw of lines) {
    const tokens = tokenize(raw);
    if (tokens.length === 0) {
      continue;
    }
    if (tokens[0] === "QUIT") {
      break;
    }
    try {
      const produced = dispatch(store, history, tokens);
      for (const line of produced) {
        output.push(line);
      }
    } catch (err) {
      if (err instanceof AppError) {
        output.push(err.code);
      } else {
        output.push("ERR SYNTAX");
      }
    }
  }
  return output;
}

function main() {
  const text = fs.readFileSync(0, "utf8");
  const lines = run(text);
  if (lines.length > 0) {
    process.stdout.write(lines.join("\n") + "\n");
  }
  return 0;
}

process.exitCode = main();
