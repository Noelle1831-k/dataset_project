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
  CAM_ADD: mutations.do_add,
  CAM_UPDATE: mutations.do_update,
  CAM_DEL: mutations.do_del,
  EVENT: mutations.do_event,
  QUERY: query.do_query,
  RANK: ranking.do_rank,
  STATS: analytics.do_stats,
  UNDO: history.do_undo,
};

function dispatch(state, tokens) {
  const name = tokens[0];
  if (!Object.prototype.hasOwnProperty.call(ROUTES, name)) {
    return ["ERR UNKNOWN_CMD"];
  }
  const handler = ROUTES[name];
  return handler(state, tokens);
}

function run(text, out) {
  const state = new store.State();
  const lines = text.split(/\r\n|\r|\n/);
  for (let i = 0; i < lines.length; i += 1) {
    const tokens = parser.tokenize(lines[i]);
    if (tokens.length === 0) {
      continue;
    }
    if (tokens[0] === "QUIT") {
      if (tokens.length !== 1) {
        out.push("ERR ARG_COUNT");
        continue;
      }
      break;
    }
    const results = dispatch(state, tokens);
    for (let k = 0; k < results.length; k += 1) {
      out.push(results[k]);
    }
  }
  return 0;
}

function main() {
  const out = [];
  run(fs.readFileSync(0, "utf8"), out);
  for (let i = 0; i < out.length; i += 1) {
    process.stdout.write(out[i] + "\n");
  }
  return 0;
}

if (require.main === module) {
  process.exitCode = main();
}

module.exports = {
  ROUTES,
  dispatch,
  run,
};
