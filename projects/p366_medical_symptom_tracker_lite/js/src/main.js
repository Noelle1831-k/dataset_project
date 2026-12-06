"use strict";

// Command router and stdin -> stdout execution loop.

const fs = require("fs");

const analytics = require("./analytics");
const history = require("./history");
const mutations = require("./mutations");
const parser = require("./parser");
const query = require("./query");
const ranking = require("./ranking");
const store = require("./store");

const TOKEN_COUNTS = {
  ADD: 6,
  UPDATE: 4,
  DEL: 2,
  UNDO: 1,
  LIST: 2,
  RANK: 2,
  STATS: 1,
  TREND: 3,
};

function createContext() {
  return {
    store: store.createStore(),
    history: history.createHistory(),
  };
}

function dispatch(ctx, toks) {
  const command = toks[0];
  if (!Object.prototype.hasOwnProperty.call(TOKEN_COUNTS, command)) {
    return ["ERR UNKNOWN_CMD"];
  }
  if (toks.length !== TOKEN_COUNTS[command]) {
    return ["ERR SYNTAX"];
  }
  if (command === "ADD") {
    return mutations.handleAdd(ctx, toks);
  }
  if (command === "UPDATE") {
    return mutations.handleUpdate(ctx, toks);
  }
  if (command === "DEL") {
    return mutations.handleDel(ctx, toks);
  }
  if (command === "UNDO") {
    return history.undo(ctx);
  }
  if (command === "LIST") {
    return query.handleList(ctx, toks);
  }
  if (command === "RANK") {
    return ranking.handleRank(ctx, toks);
  }
  if (command === "STATS") {
    return analytics.handleStats(ctx);
  }
  return analytics.handleTrend(ctx, toks);
}

function main() {
  const ctx = createContext();
  const input = fs.readFileSync(0, "utf8");
  const lines = input.split("\n");
  let index = 0;
  while (index < lines.length) {
    const toks = parser.tokenize(lines[index]);
    index += 1;
    if (toks.length === 0) {
      continue;
    }
    if (toks[0] === "QUIT") {
      break;
    }
    const rows = dispatch(ctx, toks);
    for (const row of rows) {
      process.stdout.write(row + "\n");
    }
  }
  return 0;
}

process.exitCode = main();
