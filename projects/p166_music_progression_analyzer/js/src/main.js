"use strict";

const fs = require("fs");
const parser = require("./parser");
const storeModule = require("./store");
const mutations = require("./mutations");
const history = require("./history");
const analytics = require("./analytics");
const ranking = require("./ranking");

function analyze(store, args) {
  if (args.length !== 1) {
    return ["ERR ARG"];
  }
  const target = args[0];
  if (target === "ALL") {
    return analytics.analyzeAll(store);
  }
  if (!parser.validId(target)) {
    return ["ERR ID"];
  }
  const track = store.get(target);
  if (track === null) {
    return ["ERR ID"];
  }
  return analytics.analyzeTrack(track);
}

function rank(store, args) {
  if (args.length !== 1) {
    return ["ERR ARG"];
  }
  const k = parser.parseIntStrict(args[0]);
  if (k === null) {
    return ["ERR ARG"];
  }
  return ranking.executeRank(store, k);
}

function dispatch(store, hist, tokens) {
  const command = tokens[0];
  const args = tokens.slice(1);
  if (command === "LOAD") {
    return mutations.executeLoad(store, hist, args);
  }
  if (command === "APPEND") {
    return mutations.executeAppend(store, hist, args);
  }
  if (command === "SET") {
    return mutations.executeSet(store, hist, args);
  }
  if (command === "DEL") {
    return mutations.executeDel(store, hist, args);
  }
  if (command === "UNDO") {
    return history.executeUndo(store, hist, args);
  }
  if (command === "ANALYZE") {
    return analyze(store, args);
  }
  if (command === "RANK") {
    return rank(store, args);
  }
  return ["ERR SYNTAX"];
}

function main() {
  const store = new storeModule.Store();
  const hist = new history.History();
  const raw = fs.readFileSync(0, "utf8");
  const rows = raw.split("\n");
  for (let i = 0; i < rows.length; i += 1) {
    const line = rows[i].replace(/\r/g, "");
    const tokens = parser.tokenize(line);
    if (tokens.length === 0) {
      continue;
    }
    if (tokens[0] === "QUIT") {
      break;
    }
    try {
      const outputs = dispatch(store, hist, tokens);
      for (let j = 0; j < outputs.length; j += 1) {
        console.log(outputs[j]);
      }
    } catch (error) {
      console.log("ERR SYNTAX");
    }
  }
  return 0;
}

process.exitCode = main();
