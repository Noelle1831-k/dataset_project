#!/usr/bin/env node
"use strict";

const fs = require("fs");

const analytics = require("./analytics");
const hist = require("./history");
const mutations = require("./mutations");
const parser = require("./parser");
const query = require("./query");
const ranking = require("./ranking");
const model = require("./store");

const PLAN_LIMIT = 1000000;

function handlePlan(state, args) {
  if (args.length !== 4) {
    return "ERR ARG";
  }
  const src = args[0];
  const dst = args[1];
  if (!parser.isCode(src) || !parser.isCode(dst)) {
    return "ERR ARG";
  }
  const maxMin = parser.parseBounded(args[2], 0, PLAN_LIMIT);
  const budget = parser.parseBounded(args[3], 0, PLAN_LIMIT);
  if (maxMin.status === 1 || budget.status === 1) {
    return "ERR ARG";
  }
  if (maxMin.status === 2 || budget.status === 2) {
    return "ERR RANGE";
  }
  return query.planTrip(state, src, dst, maxMin.value, budget.value);
}

function handleRank(state, args) {
  if (args.length !== 2) {
    return "ERR ARG";
  }
  const token = args[0].toUpperCase();
  const mode = token === "ALL" ? "ALL" : parser.parseMode(token);
  if (mode === null) {
    return "ERR MODE";
  }
  const limit = parser.parseBounded(args[1], 0, PLAN_LIMIT);
  if (limit.status === 1) {
    return "ERR ARG";
  }
  if (limit.status === 2) {
    return "ERR RANGE";
  }
  return ranking.rankCommand(state, mode, limit.value);
}

function handleStats(state, args) {
  if (args.length !== 1) {
    return "ERR ARG";
  }
  const token = args[0].toUpperCase();
  const mode = token === "ALL" ? "ALL" : parser.parseMode(token);
  if (mode === null) {
    return "ERR MODE";
  }
  return analytics.statsCommand(state, mode);
}

function handleUndo(state, args) {
  if (args.length !== 0) {
    return "ERR ARG";
  }
  return hist.undo(state);
}

function handleHist(state, args) {
  if (args.length !== 0) {
    return "ERR ARG";
  }
  return state.history.describe();
}

function dispatch(state, tokens) {
  const cmd = tokens[0].toUpperCase();
  const args = tokens.slice(1);
  if (cmd === "ADD") {
    return mutations.addRoute(state, state.history, args);
  }
  if (cmd === "UPD") {
    return mutations.updateRoute(state, state.history, args);
  }
  if (cmd === "DEL") {
    return mutations.deleteRoute(state, state.history, args);
  }
  if (cmd === "PLAN") {
    return handlePlan(state, args);
  }
  if (cmd === "RANK") {
    return handleRank(state, args);
  }
  if (cmd === "STATS") {
    return handleStats(state, args);
  }
  if (cmd === "UNDO") {
    return handleUndo(state, args);
  }
  if (cmd === "HIST") {
    return handleHist(state, args);
  }
  return "ERR CMD";
}

function run(text) {
  const state = new model.Store();
  const output = [];
  const lines = text.split("\n");
  for (const raw of lines) {
    const tokens = parser.splitLine(raw);
    if (tokens.length === 0) {
      continue;
    }
    if (tokens[0].toUpperCase() === "QUIT") {
      break;
    }
    output.push(dispatch(state, tokens));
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

process.exit(main());
