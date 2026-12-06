"use strict";

const fs = require("fs");
const parser = require("./parser");
const store = require("./store");
const mutations = require("./mutations");
const history = require("./history");
const query = require("./query");
const ranking = require("./ranking");
const analytics = require("./analytics");

function dispatch(state, toks) {
  const command = toks[0];
  if (command === "CANVAS") {
    return mutations.cmdCanvas(state, toks);
  }
  if (command === "DEF") {
    return mutations.cmdDef(state, toks);
  }
  if (command === "APPLY") {
    return mutations.cmdApply(state, toks);
  }
  if (command === "DELETE") {
    return mutations.cmdDelete(state, toks);
  }
  if (command === "UNDO") {
    return history.cmdUndo(state, toks);
  }
  if (command === "QUERY") {
    return query.dispatchQuery(state, toks);
  }
  if (command === "REPORT") {
    if (toks.length < 2) {
      console.log("ERR SYNTAX");
      return false;
    }
    if (toks[1] === "STATS") {
      return analytics.cmdStats(state, toks);
    }
    if (toks[1] === "RANK") {
      return ranking.cmdRank(state, toks);
    }
    console.log("ERR SYNTAX");
    return false;
  }
  console.log("ERR SYNTAX");
  return false;
}

function run(data) {
  const state = store.newState(1000, 1000);
  const lines = data.split(/\r?\n/);
  for (let i = 0; i < lines.length; i += 1) {
    const trimmed = lines[i].trim();
    if (trimmed.length === 0) {
      continue;
    }
    const toks = parser.tokenize(trimmed);
    if (toks[0] === "QUIT") {
      break;
    }
    dispatch(state, toks);
  }
  return 0;
}

function main() {
  const data = fs.readFileSync(0, "utf8");
  return run(data);
}

if (require.main === module) {
  process.exitCode = main();
}

module.exports = { dispatch, run, main };
