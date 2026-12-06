"use strict";

const fs = require("fs");
const analytics = require("./analytics");
const history = require("./history");
const mutations = require("./mutations");
const parser = require("./parser");
const query = require("./query");
const ranking = require("./ranking");
const storeModule = require("./store");

const INIT_REQUIRED = ["CONFIG", "DROP", "UNDO", "QUERY", "LIST", "RANK", "STATS", "STATE"];

function startState() {
  return storeModule.makeStore(6, 2, 3, 1);
}

function dispatch(state, tokens) {
  const name = tokens[0].toUpperCase();
  if (name === "INIT") {
    return mutations.cmdInit(state, parser.parseArgs(tokens, 4));
  }
  if (INIT_REQUIRED.indexOf(name) >= 0 && !state.inited) {
    return ["ERR NOT_INIT"];
  }
  if (name === "CONFIG") {
    return mutations.cmdConfig(state, parser.parseArgs(tokens, 3));
  }
  if (name === "DROP") {
    return mutations.cmdDrop(state, tokens);
  }
  if (name === "UNDO") {
    const snapshot = history.undo(state);
    if (snapshot === null) {
      return ["ERR HISTORY_EMPTY"];
    }
    return ["OK UNDO " + snapshot.kind + " " + snapshot.ref];
  }
  if (name === "QUERY") {
    return query.cmdQuery(state, tokens);
  }
  if (name === "LIST") {
    return query.cmdList(state, tokens);
  }
  if (name === "RANK") {
    return ranking.cmdRank(state, tokens);
  }
  if (name === "STATS") {
    if (tokens.length !== 1) {
      return ["ERR BAD_ARGS"];
    }
    return analytics.cmdStats(state);
  }
  if (name === "STATE") {
    if (tokens.length !== 1) {
      return ["ERR BAD_ARGS"];
    }
    return analytics.cmdState(state);
  }
  return ["ERR UNKNOWN_CMD"];
}

function run(lines, state) {
  const out = [];
  for (const raw of lines) {
    const line = raw.trim();
    if (line === "") {
      continue;
    }
    const tokens = parser.tokenize(line);
    if (tokens.length === 0) {
      continue;
    }
    if (tokens[0].toUpperCase() === "QUIT") {
      break;
    }
    for (const reply of dispatch(state, tokens)) {
      out.push(reply);
    }
  }
  return out;
}

function main() {
  const state = startState();
  const text = fs.readFileSync(0, "utf8");
  const lines = text.length === 0 ? [] : text.split(/\r?\n/);
  const out = run(lines, state);
  if (out.length > 0) {
    process.stdout.write(out.join("\n") + "\n");
  }
}

main();
