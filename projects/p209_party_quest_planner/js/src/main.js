"use strict";

const fs = require("fs");
const analytics = require("./analytics");
const history = require("./history");
const mutations = require("./mutations");
const parser = require("./parser");
const query = require("./query");
const ranking = require("./ranking");
const store = require("./store");

function dispatch(state, hist, tokens) {
  const command = tokens[0].toUpperCase();
  if (command === "INIT") {
    if (tokens.length !== 1) {
      return ["ERR SYNTAX"];
    }
    state.reset();
    hist.stack.length = 0;
    return ["OK INIT"];
  }
  if (command === "MEMBER") {
    return mutations.cmdMember(state, hist, tokens);
  }
  if (command === "QUEST") {
    return mutations.cmdQuest(state, hist, tokens);
  }
  if (command === "ASSIGN") {
    return mutations.cmdAssign(state, hist, tokens);
  }
  if (command === "TICK") {
    return mutations.cmdTick(state, hist, tokens);
  }
  if (command === "EVAL") {
    return ranking.cmdEval(state, hist, tokens);
  }
  if (command === "LIST") {
    return query.cmdList(state, hist, tokens);
  }
  if (command === "RANK") {
    return ranking.cmdRank(state, hist, tokens);
  }
  if (command === "STATS") {
    return analytics.cmdStats(state, hist, tokens);
  }
  if (command === "UNDO") {
    return history.cmdUndo(state, hist, tokens);
  }
  return ["ERR SYNTAX"];
}

function run() {
  const state = new store.State();
  const hist = new history.History();
  const input = fs.readFileSync(0, "utf8");
  const lines = input.split(/\r?\n/);
  for (const raw of lines) {
    const tokens = parser.tokenize(raw);
    if (tokens.length === 0) {
      continue;
    }
    if (tokens[0].toUpperCase() === "QUIT") {
      break;
    }
    const out = dispatch(state, hist, tokens);
    if (out.length > 0) {
      process.stdout.write(out.join("\n") + "\n");
    }
  }
}

run();
