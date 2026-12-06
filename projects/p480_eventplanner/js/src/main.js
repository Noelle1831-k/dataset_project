"use strict";

const fs = require("fs");
const analytics = require("./analytics");
const history = require("./history");
const mutations = require("./mutations");
const parser = require("./parser");
const query = require("./query");
const ranking = require("./ranking");
const store_mod = require("./store");

function dispatch(toks, state, hist) {
  const command = toks[0].toUpperCase();
  if (command === "EVENT") {
    return mutations.cmd_event(state, hist, toks);
  }
  if (command === "VENDOR") {
    return mutations.cmd_vendor(state, hist, toks);
  }
  if (command === "UPDATE") {
    return mutations.cmd_update(state, hist, toks);
  }
  if (command === "REMOVE") {
    return mutations.cmd_remove(state, hist, toks);
  }
  if (command === "UNDO") {
    return history.cmd_undo(state, hist);
  }
  if (command === "PLAN") {
    return ranking.cmd_plan(state, toks);
  }
  if (command === "RECOMMEND") {
    return ranking.cmd_recommend(state, toks);
  }
  if (command === "QUERY") {
    return query.cmd_query(state, toks);
  }
  if (command === "STATS") {
    return analytics.cmd_stats(state, toks);
  }
  return ["ERR UNKNOWN"];
}

function main() {
  const state = new store_mod.Store();
  const hist = new history.History();
  const raw = fs.readFileSync(0, "utf8");
  const rows = raw.split("\n");
  const out = [];
  for (let i = 0; i < rows.length; i += 1) {
    const toks = parser.tokenize(rows[i]);
    if (toks.length === 0) {
      continue;
    }
    if (toks[0].toUpperCase() === "QUIT") {
      break;
    }
    const lines = dispatch(toks, state, hist);
    for (let j = 0; j < lines.length; j += 1) {
      out.push(lines[j]);
    }
  }
  if (out.length > 0) {
    process.stdout.write(out.join("\n") + "\n");
  }
  return 0;
}

if (require.main === module) {
  process.exit(main());
}

module.exports = { dispatch, main };
