"use strict";

const fs = require("fs");
const { splitLine } = require("./parser");
const { Store } = require("./store");
const { History } = require("./history");
const { addRoute, updateRoute, deleteRoute } = require("./mutations");
const { listRoutes, planTrip } = require("./query");
const { rankRoutes } = require("./ranking");
const { statsReport } = require("./analytics");

function dispatch(tokens, store, history) {
  const command = tokens[0].toUpperCase();
  if (command === "ADD") {
    return addRoute(store, history, tokens);
  }
  if (command === "UPDATE") {
    return updateRoute(store, history, tokens);
  }
  if (command === "DEL") {
    return deleteRoute(store, history, tokens);
  }
  if (command === "UNDO") {
    if (tokens.length !== 1) {
      return ["ERR ARG"];
    }
    return history.undo(store);
  }
  if (command === "LIST") {
    return listRoutes(store, tokens);
  }
  if (command === "PLAN") {
    return planTrip(store, tokens);
  }
  if (command === "RANK") {
    return rankRoutes(store, tokens);
  }
  if (command === "STATS") {
    if (tokens.length !== 1) {
      return ["ERR ARG"];
    }
    return statsReport(store);
  }
  return ["ERR UNKNOWN"];
}

function main() {
  const data = fs.readFileSync(0, "utf8");
  const lines = data.split(/\r?\n/);
  const store = new Store();
  const history = new History();
  for (const line of lines) {
    const tokens = splitLine(line);
    if (tokens.length === 0) {
      continue;
    }
    if (tokens[0].toUpperCase() === "QUIT") {
      break;
    }
    const output = dispatch(tokens, store, history);
    for (const item of output) {
      console.log(item);
    }
  }
}

main();
