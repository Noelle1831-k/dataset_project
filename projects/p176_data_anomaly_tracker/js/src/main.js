"use strict";

const fs = require("fs");
const analytics = require("./analytics");
const history = require("./history");
const mutations = require("./mutations");
const parser = require("./parser");
const query = require("./query");
const ranking = require("./ranking");
const store = require("./store");

function execute(state, line) {
  const parts = parser.tokenize(line);
  if (parts === null) {
    return null;
  }
  const command = parts[0].toUpperCase();
  if (command === "QUIT") {
    return null;
  }
  if (command === "SERIES") {
    return mutations.createSeries(state, parts);
  }
  if (command === "DELETE") {
    return mutations.deleteSeries(state, parts);
  }
  if (command === "OBSERVE") {
    return mutations.observe(state, parts);
  }
  if (command === "ANALYZE") {
    return mutations.analyze(state, parts);
  }
  if (command === "ACK") {
    return mutations.acknowledge(state, parts);
  }
  if (command === "QUERY") {
    return routeQuery(state, parts);
  }
  if (command === "RANK") {
    return ranking.rankSeries(state, parts);
  }
  if (command === "STATS") {
    return parts.length === 1 ? analytics.globalStats(state) : "ERR SYNTAX";
  }
  if (command === "UNDO") {
    return parts.length === 1 ? history.undo(state) : "ERR SYNTAX";
  }
  return "ERR UNKNOWN";
}

function routeQuery(state, parts) {
  if (parts.length !== 4) {
    return "ERR SYNTAX";
  }
  if (!parser.validId(parts[1])) {
    return "ERR ARG";
  }
  const bounds = parser.parseBounds(parts, 2);
  if (bounds === null) {
    return "ERR ARG";
  }
  const series = state.series[parts[1]];
  if (series === undefined) {
    return "ERR NOT_FOUND";
  }
  return query.queryRange(state, series, bounds[0], bounds[1]);
}

function main() {
  const input = fs.readFileSync(0, "utf8");
  const state = store.newState();
  const lines = input.split(/\r?\n/);
  for (let i = 0; i < lines.length; i += 1) {
    const line = lines[i];
    if (line.trim() === "") {
      continue;
    }
    const result = execute(state, line);
    if (result !== null) {
      process.stdout.write(result + "\n");
    }
    if (line.trim().toUpperCase() === "QUIT") {
      break;
    }
  }
  return 0;
}

process.exitCode = main();
