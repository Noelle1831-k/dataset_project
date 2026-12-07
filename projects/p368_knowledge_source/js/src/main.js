"use strict";

const fs = require("fs");
const analytics = require("./analytics");
const mutations = require("./mutations");
const parser = require("./parser");
const query = require("./query");
const ranking = require("./ranking");
const { History } = require("./history");
const { Store } = require("./store");

function dispatch(store, history, tokens) {
  const command = tokens[0];
  const args = tokens.slice(1);
  if (command === "ADD") {
    return [mutations.addItem(store, history, args)];
  }
  if (command === "EDIT") {
    return [mutations.editItem(store, history, args)];
  }
  if (command === "DEL") {
    return [mutations.deleteItem(store, history, args)];
  }
  if (command === "SEARCH") {
    return query.runSearch(store, args);
  }
  if (command === "RANK") {
    return ranking.runRank(store, args);
  }
  if (command === "STATS") {
    return analytics.runStats(store, args);
  }
  if (command === "UNDO") {
    if (args.length !== 0) {
      return ["ERR ARG"];
    }
    const action = history.undo(store);
    if (action === null) {
      return ["ERR UNDO"];
    }
    return ["OK UNDO " + action];
  }
  return ["ERR CMD"];
}

function run() {
  const contents = fs.readFileSync(0, "utf8");
  const store = new Store();
  const history = new History();
  const output = [];
  const lines = contents.split(/\r\n|\r|\n/);
  for (const raw of lines) {
    const tokens = parser.splitLine(raw);
    if (tokens.length === 0) {
      continue;
    }
    if (tokens[0] === "QUIT") {
      if (tokens.length === 1) {
        break;
      }
      output.push("ERR ARG");
      continue;
    }
    let produced;
    try {
      produced = dispatch(store, history, tokens);
    } catch (error) {
      produced = ["ERR ARG"];
    }
    for (const line of produced) {
      output.push(line);
    }
  }
  if (output.length > 0) {
    process.stdout.write(output.join("\n") + "\n");
  }
  return 0;
}

if (require.main === module) {
  process.exitCode = run();
}
