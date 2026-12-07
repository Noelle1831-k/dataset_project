"use strict";

const fs = require("fs");

const analytics = require("./analytics");
const history = require("./history");
const mutations = require("./mutations");
const parser = require("./parser");
const query = require("./query");
const ranking = require("./ranking");
const store = require("./store");

function dispatch(state, fields) {
  const name = fields[0].toUpperCase();
  const args = fields.slice(1);
  if (name === "INIT") {
    return mutations.cmd_init(state, args);
  }
  if (name === "BUILD") {
    return mutations.cmd_build(state, args);
  }
  if (name === "UPGRADE") {
    return mutations.cmd_upgrade(state, args);
  }
  if (name === "MOVE") {
    return mutations.cmd_move(state, args);
  }
  if (name === "ENGAGE") {
    return mutations.cmd_engage(state, args);
  }
  if (name === "UNDO") {
    if (args.length > 0) {
      return ["ERR SYNTAX"];
    }
    const undone = history.undo(state);
    if (undone === null) {
      return ["ERR EMPTY"];
    }
    return [`OK UNDO ${undone}`];
  }
  if (name === "QUERY") {
    return query.cmd_query(state, args);
  }
  if (name === "RANK") {
    return ranking.cmd_rank(state, args);
  }
  if (name === "STATS") {
    return analytics.cmd_stats(state, args);
  }
  return ["ERR SYNTAX"];
}

function run(text) {
  const state = new store.Armada();
  const lines = text.split("\n");
  for (const raw of lines) {
    const fields = parser.tokenize(raw);
    if (fields === null) {
      console.log("ERR SYNTAX");
      continue;
    }
    if (fields.length === 0) {
      continue;
    }
    const name = fields[0].toUpperCase();
    if (name === "QUIT") {
      break;
    }
    if (!state.ready && name !== "INIT") {
      console.log("ERR INIT");
      continue;
    }
    for (const out of dispatch(state, fields)) {
      console.log(out);
    }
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

module.exports = { dispatch, run, main };
