"use strict";

const fs = require("fs");
const analytics = require("./analytics");
const history = require("./history");
const mutations = require("./mutations");
const parser = require("./parser");
const query = require("./query");
const ranking = require("./ranking");
const store = require("./store");

const KNOWN = new Set(["INIT", "DIVE", "SCAN", "COLLECT", "UNDO", "QUERY", "RANK", "STATS", "QUIT"]);

function execute(state, tokens) {
  const command = tokens[0];
  if (command === "QUIT") {
    if (tokens.length !== 1) {
      console.log("ERR ARG");
    }
    return { state, running: false };
  }
  if (command === "INIT") {
    if (tokens.length !== 3) {
      console.log("ERR ARG");
      return { state, running: true };
    }
    const oxygen = parser.parsePositive(tokens[1]);
    const capacity = parser.parsePositive(tokens[2]);
    if (oxygen === null || capacity === null) {
      console.log("ERR ARG");
      return { state, running: true };
    }
    return { state: mutations.initCommand(oxygen, capacity), running: true };
  }
  if (!KNOWN.has(command)) {
    console.log("ERR CMD");
    return { state, running: true };
  }
  if (state === null) {
    console.log("ERR NO_INIT");
    return { state, running: true };
  }
  if (command === "DIVE") {
    if (tokens.length !== 2) {
      console.log("ERR ARG");
    } else {
      mutations.diveCommand(state, tokens[1]);
    }
  } else if (command === "SCAN") {
    if (tokens.length !== 1) {
      console.log("ERR ARG");
    } else {
      mutations.scanCommand(state);
    }
  } else if (command === "COLLECT") {
    if (tokens.length !== 2) {
      console.log("ERR ARG");
    } else {
      mutations.collectCommand(state, tokens[1]);
    }
  } else if (command === "UNDO") {
    if (tokens.length !== 1) {
      console.log("ERR ARG");
    } else {
      history.undoCommand(state);
    }
  } else if (command === "QUERY") {
    query.queryCommand(state, tokens.slice(1));
  } else if (command === "RANK") {
    const limit = parser.parseCount(tokens.length > 1 ? tokens[1] : null, 3);
    if (tokens.length > 2 || limit === null) {
      console.log("ERR ARG");
    } else {
      ranking.rankCommand(state, limit, store.TREASURES);
    }
  } else if (command === "STATS") {
    if (tokens.length !== 1) {
      console.log("ERR ARG");
    } else {
      analytics.statsCommand(state);
    }
  }
  return { state, running: true };
}

function main() {
  const input = fs.readFileSync(0, "utf8");
  const lines = input.split(/\r?\n/);
  let state = null;
  for (const line of lines) {
    const tokens = parser.splitLine(line);
    if (tokens.length === 0) {
      continue;
    }
    const result = execute(state, tokens);
    state = result.state;
    if (!result.running) {
      break;
    }
  }
  return 0;
}

if (require.main === module) {
  process.exitCode = main();
}

module.exports = { execute, main };
