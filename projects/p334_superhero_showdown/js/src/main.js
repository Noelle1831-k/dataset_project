const fs = require("fs");

const { parseBounded, tokenize } = require("./parser");
const { History } = require("./history");
const { addCommand, fightCommand, trainCommand } = require("./mutations");
const { findByName, heroReport, rangeReport } = require("./query");
const { topReport } = require("./ranking");
const { statsReport } = require("./analytics");
const { makeStore, resetStore } = require("./store");

function reportCommand(store, tokens) {
  if (tokens.length < 2) {
    return "ERR ARG";
  }
  const mode = tokens[1].toUpperCase();
  if (mode === "TOP") {
    return topReport(store, tokens);
  }
  if (mode === "HERO") {
    return heroReport(store, tokens);
  }
  if (mode === "RANGE") {
    return rangeReport(store, tokens);
  }
  if (mode === "STATS") {
    return tokens.length === 2 ? statsReport(store) : "ERR ARG";
  }
  if (mode === "FIND") {
    return findByName(store, tokens);
  }
  return "ERR MODE";
}

function undoCommand(store, history, tokens) {
  if (tokens.length !== 2) {
    return "ERR ARG";
  }
  const steps = parseBounded(tokens[1], 0, 512);
  if (steps.code !== null) {
    return "ERR " + steps.code;
  }
  const restored = history.undo(store, steps.value);
  return "OK UNDO " + restored;
}

function dispatch(store, history, tokens) {
  const command = tokens[0].toUpperCase();
  if (command === "INIT") {
    if (tokens.length !== 1) {
      return "ERR ARG";
    }
    resetStore(store);
    history.clear();
    return "OK INIT";
  }
  if (command === "ADD") {
    return addCommand(store, history, tokens);
  }
  if (command === "TRAIN") {
    return trainCommand(store, history, tokens);
  }
  if (command === "FIGHT") {
    return fightCommand(store, history, tokens);
  }
  if (command === "UNDO") {
    return undoCommand(store, history, tokens);
  }
  if (command === "REPORT") {
    return reportCommand(store, tokens);
  }
  return "ERR CMD";
}

function run(input) {
  const store = makeStore();
  const history = new History();
  const lines = input.split(/\r?\n/);
  for (const raw of lines) {
    const tokens = tokenize(raw);
    if (tokens.length === 0) {
      continue;
    }
    if (tokens[0].toUpperCase() === "QUIT") {
      break;
    }
    let reply;
    try {
      reply = dispatch(store, history, tokens);
    } catch (error) {
      reply = "ERR CMD";
    }
    console.log(reply);
  }
  return 0;
}

const source = fs.readFileSync(0, "utf8");
process.exitCode = run(source);
