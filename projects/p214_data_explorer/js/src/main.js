"use strict";

// Command router and stdin -> stdout execution loop for the explorer.

const fs = require("fs");

const { ERR, fail, splitLine } = require("./parser");
const { Store } = require("./store");
const { History } = require("./history");
const mutations = require("./mutations");
const query = require("./query");
const analytics = require("./analytics");
const ranking = require("./ranking");

function handleUndo(store, hist, args) {
  if (args.length !== 0) {
    fail(ERR.SYNTAX);
    return;
  }
  const label = hist.undo(store);
  if (label === null) {
    fail(ERR.NO_HISTORY);
    return;
  }
  console.log("OK UNDO " + label);
}

const ROUTES = {
  CREATE: mutations.handleCreate,
  INSERT: mutations.handleInsert,
  UPDATE: mutations.handleUpdate,
  DELETE: mutations.handleDelete,
  FILTER: query.handleFilter,
  SORT: query.handleSort,
  GROUP: analytics.handleGroup,
  STATS: analytics.handleStats,
  TOP: ranking.handleTop,
  TABLES: query.handleTables,
  UNDO: handleUndo
};

function dispatch(store, hist, tokens) {
  const command = tokens[0];
  if (!Object.prototype.hasOwnProperty.call(ROUTES, command)) {
    fail(ERR.UNKNOWN_CMD);
    return;
  }
  ROUTES[command](store, hist, tokens.slice(1));
}

function run(text, store, hist) {
  const lines = text.split("\n");
  for (let i = 0; i < lines.length; i += 1) {
    const tokens = splitLine(lines[i]);
    if (tokens.length === 0) {
      continue;
    }
    if (tokens[0] === "QUIT") {
      if (tokens.length > 1) {
        fail(ERR.SYNTAX);
      }
      break;
    }
    dispatch(store, hist, tokens);
  }
}

function main() {
  const input = fs.readFileSync(0, "utf8");
  const store = new Store();
  const hist = new History();
  run(input, store, hist);
  return 0;
}

process.exitCode = main();
