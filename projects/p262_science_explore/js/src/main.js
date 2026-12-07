"use strict";

const fs = require("fs");
const parser = require("./parser");
const mutations = require("./mutations");
const history = require("./history");
const query = require("./query");
const ranking = require("./ranking");
const analytics = require("./analytics");
const { Store } = require("./store");

function dispatch(store, tokens) {
  const command = tokens[0];
  const args = tokens.slice(1);
  if (command === "ADD") {
    return mutations.add(store, args);
  }
  if (command === "SET") {
    return mutations.update(store, args);
  }
  if (command === "DEL") {
    return mutations.remove(store, args);
  }
  if (command === "RUN") {
    return mutations.run(store, args);
  }
  if (command === "UNDO") {
    return args.length > 0 ? ["ERR ARG"] : history.undo(store);
  }
  if (command === "QUERY") {
    return query.search(store, args);
  }
  if (command === "RANK") {
    return ranking.rank(store, args);
  }
  if (command === "STATS") {
    return analytics.stats(store, args);
  }
  return ["ERR CMD"];
}

function main() {
  const input = fs.readFileSync(0, "utf8");
  const store = new Store();
  const rows = input.split(/\r?\n/);
  for (const row of rows) {
    const tokens = parser.splitLine(row);
    if (tokens.length === 0) {
      continue;
    }
    if (tokens[0] === "QUIT" && tokens.length === 1) {
      break;
    }
    const response = dispatch(store, tokens);
    for (const line of response) {
      console.log(line);
    }
  }
}

main();
