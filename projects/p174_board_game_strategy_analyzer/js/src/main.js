"use strict";

const fs = require("fs");
const { tokenize, parseIntStrict, inRange } = require("./parser");
const { Store } = require("./store");
const { History } = require("./history");
const { addStrategy, moveStrategy, deleteStrategy } = require("./mutations");
const { runQuery } = require("./query");
const { formatEval, formatState, formatStats } = require("./analytics");

function handleInit(store, history, argv) {
  if (argv.length !== 2) {
    return ["ERR ARG"];
  }
  const lanes = parseIntStrict(argv[0]);
  const capacity = parseIntStrict(argv[1]);
  if (!inRange(lanes, 1, 8)) {
    return ["ERR ARG"];
  }
  if (!inRange(capacity, 1, 4096)) {
    return ["ERR ARG"];
  }
  store.reset(lanes, capacity);
  history.clear();
  return ["OK INIT " + lanes + " " + capacity];
}

function handleUndo(store, history, argv) {
  if (argv.length !== 1) {
    return ["ERR ARG"];
  }
  const steps = parseIntStrict(argv[0]);
  if (!inRange(steps, 1, 64)) {
    return ["ERR ARG"];
  }
  const applied = history.undo(steps, store);
  return ["OK UNDO " + applied];
}

function handleSingle(store, history, cmd, argv) {
  if (cmd === "ADD") {
    return [addStrategy(store, history, argv)];
  }
  if (cmd === "MOVE") {
    return [moveStrategy(store, history, argv)];
  }
  if (cmd === "DEL") {
    return [deleteStrategy(store, history, argv)];
  }
  if (cmd === "UNDO") {
    return handleUndo(store, history, argv);
  }
  if (cmd === "INIT") {
    return handleInit(store, history, argv);
  }
  if (cmd === "QUERY") {
    return runQuery(store, argv);
  }
  return null;
}

function dispatch(store, history, cmd, argv) {
  if (cmd === "STATS") {
    if (argv.length > 0) {
      return ["ERR ARG"];
    }
    return [formatStats(store)];
  }
  if (cmd === "EVAL" || cmd === "STATE") {
    if (argv.length !== 1) {
      return ["ERR ARG"];
    }
    const sid = parseIntStrict(argv[0]);
    const strat = sid === null ? undefined : store.get(sid);
    if (strat === undefined) {
      return ["ERR NO_ID"];
    }
    return [cmd === "EVAL" ? formatEval(strat) : formatState(strat)];
  }
  const handled = handleSingle(store, history, cmd, argv);
  if (handled !== null) {
    return handled;
  }
  return ["ERR CMD"];
}

function main() {
  const store = new Store();
  const history = new History();
  const buffer = fs.readFileSync(0, "utf8");
  const lines = buffer.split("\n");
  for (const raw of lines) {
    const parts = tokenize(raw);
    if (parts.length === 0) {
      continue;
    }
    if (parts[0].toUpperCase() === "QUIT") {
      console.log("BYE");
      return 0;
    }
    const cmd = parts[0].toUpperCase();
    const argv = parts.slice(1);
    let out;
    try {
      out = dispatch(store, history, cmd, argv);
    } catch (err) {
      out = ["ERR ARG"];
    }
    for (const row of out) {
      console.log(row);
    }
  }
  return 0;
}

process.exitCode = main();
