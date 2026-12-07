"use strict";

const fs = require("fs");
const parser = require("./parser");
const store = require("./store");
const mutations = require("./mutations");
const hist = require("./history");
const query = require("./query");
const ranking = require("./ranking");
const analytics = require("./analytics");

const MUTATING = ["STEP", "INVEST", "PRICE"];

function dispatch(tokens, state, records) {
  const command = parser.commandOf(tokens);
  if (command === "INIT") {
    const lines = mutations.doInit(tokens, state);
    if (!lines[0].startsWith("ERR")) {
      hist.clear(records);
    }
    return lines;
  }
  if (MUTATING.indexOf(command) >= 0) {
    const saved = store.snapshot(state);
    let lines;
    if (command === "STEP") {
      lines = mutations.doStep(tokens, state);
    } else if (command === "INVEST") {
      lines = mutations.doInvest(tokens, state);
    } else {
      lines = mutations.doPrice(tokens, state);
    }
    if (!lines[0].startsWith("ERR")) {
      hist.record(records, command, saved);
    }
    return lines;
  }
  if (command === "UNDO") {
    if (tokens.length !== 1) {
      return ["ERR SYNTAX"];
    }
    return [hist.undo(records, state)];
  }
  if (command === "QUERY") {
    return query.doQuery(tokens, state, records);
  }
  if (command === "STATS") {
    if (tokens.length !== 1) {
      return ["ERR SYNTAX"];
    }
    if (!state.initialized) {
      return ["ERR NO_INIT"];
    }
    return analytics.statsLines(state);
  }
  if (command === "EVAL") {
    if (tokens.length !== 1) {
      return ["ERR SYNTAX"];
    }
    if (!state.initialized) {
      return ["ERR NO_INIT"];
    }
    return analytics.evalLines(state);
  }
  if (command === "RANK") {
    if (tokens.length !== 1) {
      return ["ERR SYNTAX"];
    }
    if (!state.initialized) {
      return ["ERR NO_INIT"];
    }
    return ranking.rankLines(state);
  }
  return ["ERR UNKNOWN"];
}

function main() {
  const input = fs.readFileSync(0, "utf8");
  const rawLines = input.split(/\r?\n/);
  const state = store.newState();
  const records = hist.newHistory();
  for (const raw of rawLines) {
    const tokens = parser.splitTokens(raw);
    if (tokens.length === 0) {
      continue;
    }
    if (parser.commandOf(tokens) === "QUIT") {
      break;
    }
    let lines;
    try {
      lines = dispatch(tokens, state, records);
    } catch (error) {
      lines = ["ERR SYNTAX"];
    }
    for (const line of lines) {
      console.log(line);
    }
  }
}

main();
