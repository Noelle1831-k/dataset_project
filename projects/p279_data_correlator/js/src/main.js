"use strict";

const fs = require("fs");

const parser = require("./parser");
const storeMod = require("./store");
const history = require("./history");
const mutations = require("./mutations");
const query = require("./query");
const ranking = require("./ranking");
const analytics = require("./analytics");

function dispatch(store, hist, toks) {
  const name = toks[0].toUpperCase();
  if (name === "CREATE") {
    return mutations.handleCreate(store, hist, toks);
  }
  if (name === "ADD") {
    return mutations.handleAdd(store, hist, toks);
  }
  if (name === "DEL") {
    return mutations.handleDel(store, hist, toks);
  }
  if (name === "UNDO") {
    return mutations.handleUndo(store, hist, toks);
  }
  if (name === "RANGE") {
    return query.handleRange(store, toks);
  }
  if (name === "LIST") {
    return query.handleList(store, toks);
  }
  if (name === "CORR") {
    return analytics.handleCorr(store, toks);
  }
  if (name === "STATS") {
    return analytics.handleStats(store, toks);
  }
  if (name === "TOP") {
    return ranking.handleTop(store, toks);
  }
  return parser.ERR.UNKNOWN;
}

function run(text) {
  const store = new storeMod.Store();
  const hist = new history.History();
  const lines = text.split("\n");
  for (let i = 0; i < lines.length; i += 1) {
    const line = lines[i].trim();
    if (line === "") {
      continue;
    }
    const toks = parser.tokenize(line);
    if (toks.length === 0) {
      continue;
    }
    if (toks[0].toUpperCase() === "QUIT") {
      break;
    }
    process.stdout.write(dispatch(store, hist, toks) + "\n");
  }
}

function main() {
  const text = fs.readFileSync(0, "utf8");
  run(text);
}

main();
