"use strict";

const fs = require("fs");
const analytics = require("./analytics");
const history = require("./history");
const mutations = require("./mutations");
const parser = require("./parser");
const query = require("./query");
const ranking = require("./ranking");
const store = require("./store");

function describe_state(race, hist) {
  return `STATE track=${race.track_len} cars=${race.cars.length} tick=${race.tick} ` +
    `actions=${race.actions} undo=${hist.size()} heat_limit=${race.heat_limit}`;
}

function run_mutation(race, hist, handler, parts) {
  hist.record(race);
  const result = handler(race, parts);
  if (result.err !== null) {
    hist.discard();
  }
  return result;
}

function dispatch(race, hist, parts) {
  const cmd = parts[0];
  if (cmd === "INIT") {
    const result = mutations.handle_init(race, parts);
    if (result.err === null) {
      hist.clear();
    }
    return result;
  }
  if (cmd === "ADD") {
    return run_mutation(race, hist, mutations.handle_add, parts);
  }
  if (cmd === "MOVE") {
    return run_mutation(race, hist, mutations.handle_move, parts);
  }
  if (cmd === "UNDO") {
    return history.handle_undo(race, hist, parts);
  }
  if (cmd === "RANK") {
    return ranking.handle_rank(race, parts);
  }
  if (cmd === "QUERY") {
    return query.handle_query(race, parts);
  }
  if (cmd === "EVAL") {
    return analytics.handle_eval(race, parts);
  }
  if (cmd === "STATS") {
    return analytics.handle_stats(race, parts);
  }
  if (cmd === "STATE") {
    if (!race.initialized) {
      return { lines: [], err: "ERR STATE" };
    }
    if (parts.length !== 1) {
      return { lines: [], err: "ERR ARG" };
    }
    return { lines: [describe_state(race, hist)], err: null };
  }
  return { lines: [], err: "ERR CMD" };
}

function main() {
  const race = new store.Race();
  const hist = new history.History();
  const data = fs.readFileSync(0, "utf8");
  const rows = data.split(/\r?\n/);
  for (const raw of rows) {
    const parts = parser.tokenize(raw);
    if (parts.length === 0) {
      continue;
    }
    if (parts[0] === "QUIT") {
      break;
    }
    const result = dispatch(race, hist, parts);
    if (result.err !== null) {
      console.log(result.err);
      continue;
    }
    for (const line of result.lines) {
      console.log(line);
    }
  }
  return 0;
}

process.exitCode = main();

module.exports = { describe_state, run_mutation, dispatch, main };
