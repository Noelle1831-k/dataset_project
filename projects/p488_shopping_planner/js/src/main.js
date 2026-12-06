"use strict";

const fs = require("fs");

const analytics = require("./analytics");
const history = require("./history");
const mutations = require("./mutations");
const parser = require("./parser");
const query = require("./query");
const ranking = require("./ranking");
const store = require("./store");

const ROUTES = {
  LIST_ADD: mutations.handleListAdd,
  ITEM_ADD: mutations.handleItemAdd,
  ITEM_UPDATE: mutations.handleItemUpdate,
  ITEM_REMOVE: mutations.handleItemRemove,
  CHECK: mutations.handleCheck,
  ROUTE: query.handleRoute,
  TOTAL: analytics.handleTotal,
  TOP: ranking.handleTop,
  STATS: analytics.handleStats,
  FILTER: query.handleFilter,
};

function dispatch(tokens) {
  const name = tokens[0];
  if (name === "UNDO") {
    if (tokens.length !== 1) {
      console.log("ERR ARG");
      return;
    }
    history.undo();
    return;
  }
  const handler = ROUTES[name];
  if (handler === undefined) {
    console.log("ERR UNKNOWN");
    return;
  }
  handler(tokens);
}

function main() {
  store.reset();
  history.reset();
  const raw = fs.readFileSync(0, "utf8");
  const lines = raw.split("\n");
  for (const line of lines) {
    const tokens = parser.splitWs(line);
    if (tokens.length === 0) {
      continue;
    }
    if (tokens.length > parser.MAX_TOKENS) {
      console.log("ERR ARG");
      continue;
    }
    if (tokens[0] === "QUIT") {
      break;
    }
    dispatch(tokens);
  }
  return 0;
}

process.exitCode = main();
