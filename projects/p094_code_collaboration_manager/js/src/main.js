"use strict";

const fs = require("fs");
const analytics = require("./analytics");
const history = require("./history");
const mutations = require("./mutations");
const ps = require("./parser");
const query = require("./query");
const ranking = require("./ranking");
const st = require("./store");

const ROUTES = {
  DEV: mutations.handleDev,
  FILE: mutations.handleFile,
  OPEN: mutations.handleOpen,
  EDIT: mutations.handleEdit,
  COMMIT: mutations.handleCommit,
  UNDO: history.undo,
  QUERY: query.handleQuery,
  FIND: query.handleFind,
  REVIEW: ranking.handleReview,
  TOP: ranking.handleTop,
  STATS: analytics.handleStats,
};

function dispatch(store, line) {
  const tokens = ps.tokenize(line);
  if (tokens.length === 0) {
    return null;
  }
  const handler = ROUTES[tokens[0]];
  if (handler === undefined) {
    return "ERR SYNTAX";
  }
  return handler(store, tokens);
}

function run(text) {
  const store = new st.Store();
  const lines = text.split("\n");
  for (const raw of lines) {
    const tokens = ps.tokenize(raw);
    if (tokens.length === 0) {
      continue;
    }
    if (tokens[0] === "QUIT") {
      break;
    }
    const result = dispatch(store, raw);
    if (result === null) {
      continue;
    }
    process.stdout.write(result + "\n");
  }
  return 0;
}

if (require.main === module) {
  run(fs.readFileSync(0, "utf8"));
}

module.exports = { dispatch, run };
