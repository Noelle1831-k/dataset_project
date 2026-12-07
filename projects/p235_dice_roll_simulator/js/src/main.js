"use strict";

const fs = require("fs");
const parser = require("./parser");
const store = require("./store");
const mutations = require("./mutations");
const history = require("./history");
const query = require("./query");
const ranking = require("./ranking");
const analytics = require("./analytics");

function dispatch(st, toks) {
  const cmd = toks[0];
  if (cmd === "INIT") {
    return mutations.runInit(st, toks);
  }
  if (cmd === "ROLL") {
    return mutations.runRoll(st, toks);
  }
  if (cmd === "DROP") {
    return mutations.runDrop(st, toks);
  }
  if (cmd === "UNDO") {
    return history.runUndo(st, toks);
  }
  if (cmd === "RANK") {
    return ranking.runRank(st, toks);
  }
  if (cmd === "QUERY") {
    return query.runQuery(st, toks);
  }
  if (cmd === "STATS") {
    return analytics.runStats(st, toks);
  }
  return parser.fail("E_SYNTAX");
}

function main() {
  const data = fs.readFileSync(0, "utf8");
  const raw = data.split("\n");
  const st = store.newState();
  for (let i = 0; i < raw.length; i += 1) {
    const line = raw[i].trim();
    if (line.length === 0) {
      continue;
    }
    const toks = parser.tokenize(line);
    if (toks[0] === "QUIT") {
      break;
    }
    const out = dispatch(st, toks);
    if (out.length > 0) {
      console.log(out);
    }
  }
}

main();
