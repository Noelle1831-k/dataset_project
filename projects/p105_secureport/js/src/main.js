"use strict";

const fs = require("fs");
const parser = require("./parser");
const store = require("./store");
const mutations = require("./mutations");
const history = require("./history");
const query = require("./query");
const ranking = require("./ranking");
const analytics = require("./analytics");

function dispatch(registry, hist, tokens) {
  const command = tokens[0].toUpperCase();
  const args = tokens.slice(1);
  for (let index = 0; index < args.length; index += 1) {
    if (args[index].length === 0) {
      return ["ERR SYNTAX"];
    }
  }
  if (command === "ADD") {
    return mutations.addPort(registry, hist, args);
  }
  if (command === "UPD") {
    return mutations.updatePort(registry, hist, args);
  }
  if (command === "DEL") {
    return mutations.deletePort(registry, hist, args);
  }
  if (command === "CONN") {
    return mutations.connect(registry, hist, args);
  }
  if (command === "LIST") {
    return query.listPorts(registry, args);
  }
  if (command === "SCAN") {
    return query.rangeScan(registry, args);
  }
  if (command === "TOP") {
    return ranking.topPorts(registry, args);
  }
  if (command === "STATS") {
    if (args.length > 0) {
      return ["ERR ARG"];
    }
    return analytics.stats(registry);
  }
  if (command === "UNDO") {
    if (args.length > 0) {
      return ["ERR ARG"];
    }
    return history.undo(registry, hist);
  }
  return ["ERR SYNTAX"];
}

function run(input) {
  const registry = store.newStore();
  const hist = history.newHistory();
  const lines = input.split("\n");
  for (let index = 0; index < lines.length; index += 1) {
    const tokens = parser.tokenize(lines[index]);
    if (tokens.length === 0) {
      continue;
    }
    if (tokens[0].toUpperCase() === "QUIT") {
      break;
    }
    const output = dispatch(registry, hist, tokens);
    if (output.length > 0) {
      process.stdout.write(output.join("\n") + "\n");
    }
  }
}

run(fs.readFileSync(0, "utf8"));
