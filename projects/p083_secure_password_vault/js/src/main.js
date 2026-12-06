"use strict";

const fs = require("fs");
const analytics = require("./analytics");
const historyModule = require("./history");
const mutations = require("./mutations");
const parser = require("./parser");
const query = require("./query");
const ranking = require("./ranking");
const storeModule = require("./store");

function dispatch(store, history, tokens) {
  const command = tokens[0].toUpperCase();
  if (command === "VAULT") {
    return mutations.vaultNew(store, history, tokens);
  }
  if (command === "ADD") {
    return mutations.addEntry(store, history, tokens);
  }
  if (command === "EDIT") {
    return mutations.editEntry(store, history, tokens);
  }
  if (command === "DEL") {
    return mutations.deleteEntry(store, history, tokens);
  }
  if (command === "UNDO") {
    if (tokens.length !== 1) {
      return ["ERR ARG"];
    }
    return historyModule.undo(store, history);
  }
  if (command === "SEARCH") {
    return query.search(store, tokens);
  }
  if (command === "RANK") {
    return ranking.rank(store, tokens);
  }
  if (command === "STATS") {
    return analytics.statsLine(store, tokens);
  }
  if (command === "GEN") {
    return mutations.genPassword(store, tokens);
  }
  return ["ERR CMD"];
}

function run(text) {
  const store = new storeModule.Store();
  const history = new historyModule.History();
  const output = [];
  const lines = text.split("\n");
  for (const raw of lines) {
    const tokens = parser.tokenize(raw);
    if (tokens.length === 0) {
      continue;
    }
    const keyword = tokens[0].toUpperCase();
    if (keyword === "QUIT" || keyword === "EOF") {
      break;
    }
    for (const reply of dispatch(store, history, tokens)) {
      output.push(reply);
    }
  }
  if (output.length > 0) {
    process.stdout.write(output.join("\n") + "\n");
  }
}

function main() {
  const text = fs.readFileSync(0, "utf8");
  run(text);
}

main();
