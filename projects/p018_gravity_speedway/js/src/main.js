"use strict";

// Command router and the stdin -> stdout execution loop for Gravity Speedway.

const fs = require("fs");
const { arityOk, emit, parseInteger, tokenize } = require("./parser");
const { RaceState } = require("./store");
const analytics = require("./analytics");
const history = require("./history");
const mutations = require("./mutations");
const query = require("./query");
const ranking = require("./ranking");

const MUTATORS = {
  ADD: mutations.applyAdd,
  STEP: mutations.applyStep,
  HAZARD: mutations.applyHazard,
};

const READERS = {
  QUERY: query.applyQuery,
  LIST: query.applyList,
  RANK: ranking.applyRank,
  SCORE: mutations.applyScore,
  STATS: analytics.applyStats,
  TRACK: query.applyTrack,
};

function doInit(state, args) {
  if (!arityOk(args, 2)) {
    return "ERR ARGS";
  }
  const length = parseInteger(args[0]);
  if (length === null) {
    return "ERR ARGS";
  }
  const energy = parseInteger(args[1]);
  if (energy === null) {
    return "ERR ARGS";
  }
  if (length < 1 || length > 100000) {
    return "ERR RANGE";
  }
  if (energy < 1 || energy > 100000) {
    return "ERR RANGE";
  }
  state.reset(length, energy);
  return `OK INIT ${length} ${energy}`;
}

function dispatch(state, line) {
  const tokens = tokenize(line);
  if (tokens.length === 0) {
    return [];
  }
  const cmd = tokens[0].toUpperCase();
  const args = tokens.slice(1);
  if (cmd === "QUIT") {
    return null;
  }
  if (cmd === "INIT") {
    return [doInit(state, args)];
  }
  if (!state.initialized) {
    return ["ERR NOINIT"];
  }
  if (cmd === "UNDO") {
    return [history.applyUndo(state, args)];
  }
  if (Object.prototype.hasOwnProperty.call(MUTATORS, cmd)) {
    history.record(state, cmd);
    const result = MUTATORS[cmd](state, args);
    if (result.startsWith("ERR")) {
      history.discard(state);
    }
    return [result];
  }
  if (Object.prototype.hasOwnProperty.call(READERS, cmd)) {
    return READERS[cmd](state, args);
  }
  return ["ERR CMD"];
}

function run(input) {
  const state = new RaceState();
  const lines = input.split("\n");
  for (let i = 0; i < lines.length; i += 1) {
    let raw = lines[i];
    if (raw.endsWith("\r")) {
      raw = raw.slice(0, raw.length - 1);
    }
    const result = dispatch(state, raw);
    if (result === null) {
      return 0;
    }
    if (Array.isArray(result)) {
      for (let k = 0; k < result.length; k += 1) {
        emit(result[k]);
      }
    } else {
      emit(result);
    }
  }
  return 0;
}

function main() {
  const input = fs.readFileSync(0, "utf8");
  return run(input);
}

if (require.main === module) {
  process.exit(main());
}

module.exports = { doInit, dispatch, run, main };
