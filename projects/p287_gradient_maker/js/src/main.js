"use strict";

const fs = require("fs");

const analytics = require("./analytics");
const history = require("./history");
const mutations = require("./mutations");
const parser = require("./parser");
const ranking = require("./ranking");
const storeMod = require("./store");

function dispatch(store, hist, toks) {
  const cmd = toks[0];
  const args = toks.slice(1);
  if (cmd === "DEF") {
    return mutations.handleDef(store, hist, args);
  }
  if (cmd === "STOP") {
    return mutations.handleStop(store, hist, args);
  }
  if (cmd === "SET") {
    return mutations.handleSet(store, hist, args);
  }
  if (cmd === "DEL") {
    return mutations.handleDel(store, hist, args);
  }
  if (cmd === "UNDO") {
    return history.handleUndo(store, hist, args);
  }
  if (cmd === "SAMPLE") {
    return analytics.handleSample(store, args);
  }
  if (cmd === "TOP") {
    return ranking.handleTop(store, args);
  }
  if (cmd === "STATS") {
    if (args.length > 0) {
      return ["ERR ARG"];
    }
    return analytics.statsLines(store);
  }
  return ["ERR CMD"];
}

function run() {
  const input = fs.readFileSync(0, "utf8");
  const lines = input.split("\n");
  const store = new storeMod.Store();
  const hist = new history.History();
  for (let i = 0; i < lines.length; i += 1) {
    const toks = parser.tokens(lines[i]);
    if (toks.length === 0) {
      continue;
    }
    if (toks[0] === "QUIT") {
      break;
    }
    const out = dispatch(store, hist, toks);
    for (let j = 0; j < out.length; j += 1) {
      console.log(out[j]);
    }
  }
}

run();
