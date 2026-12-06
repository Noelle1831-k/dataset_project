"use strict";

const fs = require("fs");
const parser = require("./parser");
const storeModule = require("./store");
const mutations = require("./mutations");
const { History } = require("./history");
const query = require("./query");
const ranking = require("./ranking");
const analytics = require("./analytics");

function numbers(tokens) {
  const values = [];
  for (const token of tokens) {
    const value = parser.parseInteger(token);
    if (value === null) {
      return null;
    }
    values.push(value);
  }
  return values;
}

function mutate(store, state, action, args) {
  const snap = store.snapshot();
  const result = action(...args);
  if (!result.startsWith("ERR")) {
    state.push(snap);
  }
  return result;
}

function handleAdd(store, state, args) {
  if (args.length !== 7) {
    return "ERR SYNTAX";
  }
  const terrain = parser.parseEnum(args[2], storeModule.TERRAINS);
  if (terrain === null || !parser.validName(args[0]) || !parser.validName(args[1])) {
    return "ERR ARG";
  }
  const nums = numbers(args.slice(3, 7));
  if (nums === null) {
    return "ERR ARG";
  }
  return mutate(store, state, mutations.addKingdom, [store, args[0], args[1], terrain, ...nums]);
}

function handleBuild(store, state, args) {
  if (args.length !== 3) {
    return "ERR SYNTAX";
  }
  const kind = parser.parseEnum(args[1], Object.keys(storeModule.BUILD_COSTS));
  const count = parser.parseInteger(args[2]);
  if (kind === null || count === null) {
    return "ERR ARG";
  }
  return mutate(store, state, mutations.build, [store, args[0], kind, count]);
}

function handleTrain(store, state, args) {
  if (args.length !== 3) {
    return "ERR SYNTAX";
  }
  const unit = parser.parseEnum(args[1], Object.keys(storeModule.UNIT_COSTS));
  const units = parser.parseInteger(args[2]);
  if (unit === null || units === null) {
    return "ERR ARG";
  }
  return mutate(store, state, mutations.train, [store, args[0], unit, units]);
}

function handleBattle(store, state, args) {
  if (args.length !== 3) {
    return "ERR SYNTAX";
  }
  const units = parser.parseInteger(args[2]);
  if (units === null) {
    return "ERR ARG";
  }
  return mutate(store, state, mutations.battle, [store, args[0], args[1], units]);
}

function handleTick(store, state, args) {
  if (args.length !== 1) {
    return "ERR SYNTAX";
  }
  const turns = parser.parseInteger(args[0]);
  if (turns === null || turns < 1 || turns > 99) {
    return "ERR ARG";
  }
  return mutate(store, state, mutations.tick, [store, turns]);
}

function execute(store, state, parts) {
  const command = parts[0].toUpperCase();
  const args = parts.slice(1);
  if (command === "ADD") {
    return handleAdd(store, state, args);
  }
  if (command === "BUILD") {
    return handleBuild(store, state, args);
  }
  if (command === "TRAIN") {
    return handleTrain(store, state, args);
  }
  if (command === "BATTLE") {
    return handleBattle(store, state, args);
  }
  if (command === "TICK") {
    return handleTick(store, state, args);
  }
  if (command === "UNDO") {
    if (args.length > 1) {
      return "ERR SYNTAX";
    }
    const steps = args.length === 0 ? 1 : parser.parseInteger(args[0]);
    if (steps === null) {
      return "ERR ARG";
    }
    return state.undo(store, steps);
  }
  if (command === "STATE") {
    if (args.length > 1) {
      return "ERR SYNTAX";
    }
    return query.state(store, args.length === 0 ? null : args[0]);
  }
  if (command === "RANK") {
    if (args.length !== 1) {
      return "ERR SYNTAX";
    }
    const limit = parser.parseInteger(args[0]);
    if (limit === null) {
      return "ERR ARG";
    }
    return ranking.rank(store, limit);
  }
  if (command === "STATS") {
    if (args.length > 0) {
      return "ERR SYNTAX";
    }
    return analytics.stats(store, state.depth(), state.total());
  }
  return "ERR SYNTAX";
}

function main() {
  const input = fs.readFileSync(0, "utf8");
  const store = new storeModule.Store();
  const state = new History();
  for (const line of input.split("\n")) {
    if (line.trim() === "") {
      continue;
    }
    const parts = parser.tokenize(line);
    if (parts.length === 0) {
      continue;
    }
    if (parts[0].toUpperCase() === "QUIT") {
      break;
    }
    process.stdout.write(execute(store, state, parts) + "\n");
  }
  return 0;
}

process.exitCode = main();
