"use strict";

const fs = require("fs");
const analytics = require("./analytics");
const history = require("./history");
const mutations = require("./mutations");
const parser = require("./parser");
const query = require("./query");
const ranking = require("./ranking");
const storeModule = require("./store");

function dispatch(store, hist, tok) {
  const head = tok[0].toUpperCase();
  if (head === "INIT") {
    return mutations.doInit(store, hist, tok);
  }
  if (head === "ADD") {
    return mutations.doAdd(store, hist, tok);
  }
  if (head === "HINT") {
    return mutations.doHint(store, hist, tok);
  }
  if (head === "SOLVE") {
    return mutations.doSolve(store, hist, tok);
  }
  if (head === "MOVE") {
    return mutations.doMove(store, hist, tok);
  }
  if (head === "QUERY") {
    return query.doQuery(store, tok);
  }
  if (head === "RANK") {
    return ranking.doRank(store, tok);
  }
  if (head === "UNDO") {
    if (!store.ready) {
      return ["ERR INIT"];
    }
    if (!parser.arity(tok, 1)) {
      return ["ERR ARG"];
    }
    return history.undo(store, hist);
  }
  if (head === "STATS") {
    if (!store.ready) {
      return ["ERR INIT"];
    }
    return analytics.doStats(store);
  }
  if (head === "STATE") {
    if (!store.ready) {
      return ["ERR INIT"];
    }
    return analytics.doState(store, hist);
  }
  return ["ERR CMD"];
}

function run() {
  const text = fs.readFileSync(0, "utf8");
  const store = new storeModule.Store();
  const hist = new history.History();
  const lines = text.split("\n");
  for (let i = 0; i < lines.length; i += 1) {
    const line = lines[i].trim();
    if (line === "" || line.startsWith("#")) {
      continue;
    }
    const tok = parser.tokens(line);
    if (tok.length === 0) {
      continue;
    }
    if (tok[0].toUpperCase() === "QUIT") {
      break;
    }
    const out = dispatch(store, hist, tok);
    for (let k = 0; k < out.length; k += 1) {
      process.stdout.write(out[k] + "\n");
    }
  }
  return 0;
}

process.exitCode = run();
