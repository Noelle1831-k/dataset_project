"use strict";

const fs = require("fs");
const parser = require("./parser");
const store = require("./store");
const history = require("./history");
const mutations = require("./mutations");
const query = require("./query");
const ranking = require("./ranking");
const analytics = require("./analytics");

const HANDLERS = {
  SUITE: mutations.cmdSuite,
  CASE: mutations.cmdCase,
  UPDATE: mutations.cmdUpdate,
  DEL: mutations.cmdDel,
  UNDO: history.cmdUndo,
  QUERY: query.cmdQuery,
  SCHEDULE: ranking.cmdSchedule,
  RANK: ranking.cmdRank,
  STATS: analytics.cmdStats,
};

function dispatch(state, hist, tokens) {
  const verb = parser.commandName(tokens[0]);
  const handler = HANDLERS[verb];
  if (handler === undefined) {
    return ["ERR CMD"];
  }
  try {
    return handler(state, hist, tokens);
  } catch (err) {
    return ["ERR ARG"];
  }
}

function run(text) {
  const state = store.makeStore();
  const hist = [];
  const lines = text.split(/\r?\n/);
  const out = [];
  for (const raw of lines) {
    const tokens = parser.splitLine(raw);
    if (tokens.length === 0) {
      continue;
    }
    if (parser.commandName(tokens[0]) === "QUIT") {
      break;
    }
    const rows = dispatch(state, hist, tokens);
    for (const row of rows) {
      out.push(row);
    }
  }
  if (out.length > 0) {
    process.stdout.write(out.join("\n") + "\n");
  }
  return 0;
}

function main() {
  const text = fs.readFileSync(0, "utf8");
  return run(text);
}

if (require.main === module) {
  process.exitCode = main();
}

module.exports = { HANDLERS, dispatch, run, main };
