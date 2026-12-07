"use strict";

// stdin -> stdout dispatcher loop.

const fs = require("fs");
const analytics = require("./analytics");
const history = require("./history");
const mutations = require("./mutations");
const parser = require("./parser");
const query = require("./query");
const ranking = require("./ranking");
const store = require("./store");

function cmdStats(state, args) {
  if (args.length === 0) {
    const summary = analytics.globalStats(state);
    return ["STATS cars=" + summary.cars + " races=" + summary.count + " total=" +
      summary.total + " avg=" + summary.avg + " best=" + summary.best];
  }
  if (args.length !== 1) {
    return ["ERR ARGS"];
  }
  const car = store.getCar(state, args[0]);
  if (car === null) {
    return ["ERR NO_CAR"];
  }
  const summary = analytics.carStats(state, car.cid);
  return ["STATS " + car.cid + " races=" + summary.count + " total=" + summary.total +
    " avg=" + summary.avg + " best=" + summary.best];
}

function handle(state, hist, line) {
  const tokens = parser.tokenize(line);
  if (tokens.length === 0) {
    return [];
  }
  const cmd = tokens[0].toUpperCase();
  const args = tokens.slice(1);
  if (cmd === "QUIT") {
    return null;
  }
  if (cmd === "INIT") {
    if (args.length !== 1) {
      return ["ERR ARGS"];
    }
    if (!parser.validId(args[0])) {
      return ["ERR DOMAIN"];
    }
    hist.clear();
    state.reset(args[0]);
    state.initialized = true;
    return ["OK " + args[0]];
  }
  if (!state.initialized) {
    return ["ERR NO_INIT"];
  }
  if (cmd === "ADD_CAR") {
    return [mutations.addCar(state, hist, args)];
  }
  if (cmd === "TUNE") {
    return [mutations.tune(state, hist, args)];
  }
  if (cmd === "RACE") {
    return [mutations.race(state, hist, args)];
  }
  if (cmd === "WEATHER") {
    return [mutations.weather(state, hist, args)];
  }
  if (cmd === "UNDO") {
    if (args.length > 0) {
      return ["ERR ARGS"];
    }
    if (!hist.undo(state)) {
      return ["ERR EMPTY_HISTORY"];
    }
    return ["OK " + hist.depth()];
  }
  if (cmd === "RANK") {
    return ranking.cmdRank(state, args);
  }
  if (cmd === "QUERY") {
    return query.cmdQuery(state, args);
  }
  if (cmd === "STATS") {
    return cmdStats(state, args);
  }
  return ["ERR SYNTAX"];
}

function run() {
  const payload = fs.readFileSync(0, "utf8");
  const lines = payload.split("\n");
  const state = new store.State();
  const hist = new history.History();
  for (let i = 0; i < lines.length; i += 1) {
    const line = lines[i].trim();
    if (line.length === 0) {
      continue;
    }
    const out = handle(state, hist, line);
    if (out === null) {
      break;
    }
    for (let j = 0; j < out.length; j += 1) {
      process.stdout.write(out[j] + "\n");
    }
  }
  return 0;
}

if (require.main === module) {
  process.exitCode = run();
}

module.exports = { handle, cmdStats, run };
