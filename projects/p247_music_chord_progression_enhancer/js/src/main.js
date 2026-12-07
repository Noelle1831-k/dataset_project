"use strict";

// Command router and the stdin -> stdout execution loop.

const fs = require("fs");
const mutations = require("./mutations");
const query = require("./query");
const ranking = require("./ranking");
const analytics = require("./analytics");
const storeModule = require("./store");
const historyModule = require("./history");

function dispatch(store, hist, line) {
  const toks = line.split(/\s+/);
  if (toks.length === 0 || toks[0].length === 0) {
    return [];
  }
  const cmd = toks[0];
  const args = toks.slice(1);
  if (cmd === "LOAD") {
    return mutations.opLoad(store, hist, args);
  }
  if (cmd === "ADD") {
    return mutations.opAdd(store, hist, args);
  }
  if (cmd === "SET") {
    return mutations.opSet(store, hist, args);
  }
  if (cmd === "DEL") {
    return mutations.opDel(store, hist, args);
  }
  if (cmd === "SUGGEST") {
    return ranking.opSuggest(store, args);
  }
  if (cmd === "ANALYZE") {
    return analytics.opAnalyze(store, args);
  }
  if (cmd === "SHOW") {
    return query.opShow(store, args);
  }
  if (cmd === "RANK") {
    return ranking.opRank(store, args);
  }
  if (cmd === "STATS") {
    return analytics.opStats(store, args);
  }
  if (cmd === "UNDO") {
    if (args.length !== 0) {
      return ["ERR SYNTAX"];
    }
    const label = hist.undo(store);
    if (label === null) {
      return ["ERR EMPTY"];
    }
    return ["OK UNDO " + label];
  }
  if (cmd === "QUIT") {
    return null;
  }
  return ["ERR UNKNOWN_CMD"];
}

function run(text) {
  const store = new storeModule.Store();
  const hist = new historyModule.History();
  const lines = text.split("\n");
  const out = [];
  for (let i = 0; i < lines.length; i += 1) {
    const line = lines[i].trim();
    if (line.length === 0) {
      continue;
    }
    const result = dispatch(store, hist, line);
    if (result === null) {
      break;
    }
    for (let j = 0; j < result.length; j += 1) {
      out.push(result[j]);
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
  main();
}

module.exports = { dispatch: dispatch, run: run };
