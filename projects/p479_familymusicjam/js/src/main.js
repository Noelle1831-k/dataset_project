"use strict";

const fs = require("fs");
const parser = require("./parser");
const storeModule = require("./store");
const mutations = require("./mutations");
const historyModule = require("./history");
const query = require("./query");
const analytics = require("./analytics");

function dispatch(store, hist, tokens) {
  const cmd = tokens[0].toUpperCase();
  if (cmd === "ADD") {
    return mutations.doAdd(store, hist, tokens);
  }
  if (cmd === "SET") {
    return mutations.doSet(store, hist, tokens);
  }
  if (cmd === "DEL") {
    return mutations.doDel(store, hist, tokens);
  }
  if (cmd === "UNDO") {
    return historyModule.doUndo(store, hist, tokens);
  }
  if (cmd === "LIST") {
    return query.doList(store, tokens);
  }
  if (cmd === "MIX") {
    if (tokens.length !== 1) {
      return ["ERR " + parser.ERR_SYNTAX];
    }
    return query.doMix(query.filterTracks(store, null));
  }
  if (cmd === "STATS") {
    return analytics.doStats(store, tokens);
  }
  return ["ERR " + parser.ERR_SYNTAX];
}

function run(text) {
  const store = new storeModule.Store();
  const hist = new historyModule.History();
  const out = [];
  const lines = text.split("\n");
  for (let i = 0; i < lines.length; i += 1) {
    const tokens = parser.tokenize(lines[i]);
    if (tokens.length === 0) {
      continue;
    }
    const head = tokens[0].toUpperCase();
    if (head === "QUIT" || head === "EOF") {
      break;
    }
    const produced = dispatch(store, hist, tokens);
    for (let j = 0; j < produced.length; j += 1) {
      out.push(produced[j]);
    }
  }
  return out;
}

function main() {
  const text = fs.readFileSync(0, "utf8");
  const out = run(text);
  if (out.length > 0) {
    process.stdout.write(out.join("\n") + "\n");
  }
}

main();
