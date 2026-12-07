"use strict";

const fs = require("fs");
const parser = require("./parser");
const store = require("./store");
const mutations = require("./mutations");
const history = require("./history");
const query = require("./query");
const ranking = require("./ranking");
const analytics = require("./analytics");

function handleState(state, args) {
  if (!state.active) {
    return ["ERR STATE"];
  }
  if (args.length !== 0) {
    return ["ERR STATE_ARGS"];
  }
  return [
    "OK STATE home=" +
      store.teamScore(state, store.HOME) +
      " away=" +
      store.teamScore(state, store.AWAY) +
      " tick=" +
      state.tick +
      " events=" +
      state.events.length +
      " undone=" +
      state.undone +
      " period=" +
      state.period,
  ];
}

function dispatch(state, tokens) {
  const verb = tokens[0].toUpperCase();
  const rest = tokens.slice(1);
  if (verb === "INIT") {
    return mutations.handleInit(state, rest);
  }
  if (verb === "TEAM") {
    return mutations.handleTeam(state, rest);
  }
  if (verb === "SCORE") {
    return mutations.handleScore(state, rest);
  }
  if (verb === "UNDO") {
    return history.handleUndo(state, rest);
  }
  if (verb === "QUERY") {
    return query.handleQuery(state, tokens);
  }
  if (verb === "RANK") {
    return ranking.handleRank(state, rest);
  }
  if (verb === "STATS") {
    return analytics.handleStats(state, rest);
  }
  if (verb === "STATE") {
    return handleState(state, rest);
  }
  return ["ERR CMD"];
}

function runStream(text, write) {
  const state = store.newState();
  const lines = text.split(/\r?\n/);
  for (const line of lines) {
    const tokens = parser.tokenize(line);
    if (tokens.length === 0) {
      continue;
    }
    if (tokens[0].toUpperCase() === "QUIT") {
      return;
    }
    for (const out of dispatch(state, tokens)) {
      write(out + "\n");
    }
  }
}

function main() {
  const text = fs.readFileSync(0, "utf8");
  runStream(text, (line) => process.stdout.write(line));
}

main();

module.exports = { handleState, dispatch, runStream };
