"use strict";

const fs = require("fs");
const analytics = require("./analytics");
const history = require("./history");
const mutations = require("./mutations");
const parser = require("./parser");
const query = require("./query");
const ranking = require("./ranking");
const store = require("./store");

function numericArgs(args) {
  const values = [];
  for (let index = 0; index < args.length; index += 1) {
    const value = parser.parseInteger(args[index]);
    if (value === null) {
      return null;
    }
    values.push(value);
  }
  return values;
}

function dispatchState(world, args) {
  if (!parser.arity(args, 1)) {
    return "ERR ARGS";
  }
  const fighter = world.find(args[0]);
  if (fighter === undefined) {
    return "ERR ID";
  }
  const status = fighter.alive ? "alive" : "dead";
  return "OK STATE " + fighter.fid + " " + fighter.hp + " " + fighter.maxHp + " " +
    fighter.atk + " " + fighter.defense + " " + fighter.energy + " " +
    fighter.score + " " + fighter.kills + " " + status;
}

function dispatchQuery(world, args) {
  if (args.length === 0) {
    return "ERR ARGS";
  }
  const mode = args[0].toLowerCase();
  if (mode === query.MODE_HP) {
    if (!parser.arity(args, 3)) {
      return "ERR ARGS";
    }
    const bounds = numericArgs(args.slice(1));
    if (bounds === null) {
      return "ERR ARGS";
    }
    const low = bounds[0];
    const high = bounds[1];
    if (low < 0 || high > 1000000000 || low > high) {
      return "ERR RANGE";
    }
    return query.scan(world, mode, low, high);
  }
  if (!query.knownMode(mode)) {
    return "ERR MODE";
  }
  if (!parser.arity(args, 1)) {
    return "ERR ARGS";
  }
  return query.scan(world, mode, 0, 0);
}

function dispatch(world, tokens) {
  const verb = tokens[0].toLowerCase();
  const args = tokens.slice(1);
  if (verb === "quit") {
    return null;
  }
  if (verb === "init") {
    if (!parser.arity(args, 2)) {
      return "ERR ARGS";
    }
    const values = numericArgs(args);
    if (values === null) {
      return "ERR ARGS";
    }
    return mutations.cmdInit(world, values[0], values[1]);
  }
  if (verb === "add") {
    if (!parser.arity(args, 4)) {
      return "ERR ARGS";
    }
    const values = numericArgs(args.slice(1));
    if (values === null) {
      return "ERR ARGS";
    }
    return mutations.cmdAdd(world, args[0], values[0], values[1], values[2]);
  }
  if (verb === "act") {
    if (!parser.arity(args, 3)) {
      return "ERR ARGS";
    }
    return mutations.cmdAct(world, args[0], args[1], args[2].toLowerCase());
  }
  if (verb === "step") {
    if (!parser.arity(args, 1)) {
      return "ERR ARGS";
    }
    const value = parser.parseInteger(args[0]);
    if (value === null) {
      return "ERR ARGS";
    }
    return mutations.cmdStep(world, value);
  }
  if (verb === "undo") {
    if (!parser.arity(args, 1)) {
      return "ERR ARGS";
    }
    const value = parser.parseInteger(args[0]);
    if (value === null) {
      return "ERR ARGS";
    }
    if (value < 0) {
      return "ERR RANGE";
    }
    return history.run(world, value);
  }
  if (verb === "unlock") {
    if (!parser.arity(args, 1)) {
      return "ERR ARGS";
    }
    return mutations.cmdUnlock(world, args[0].toLowerCase());
  }
  if (verb === "state") {
    return dispatchState(world, args);
  }
  if (verb === "query") {
    return dispatchQuery(world, args);
  }
  if (verb === "rank") {
    if (!parser.arity(args, 1)) {
      return "ERR ARGS";
    }
    const value = parser.parseInteger(args[0]);
    if (value === null) {
      return "ERR ARGS";
    }
    if (value < 1 || value > 1000) {
      return "ERR RANGE";
    }
    return ranking.run(world, value);
  }
  if (verb === "stats") {
    if (args.length !== 0) {
      return "ERR ARGS";
    }
    return analytics.summarize(world);
  }
  return "ERR CMD";
}

function main() {
  const world = new store.World();
  const raw = fs.readFileSync(0, "utf8");
  const lines = raw.split("\n");
  for (let index = 0; index < lines.length; index += 1) {
    const tokens = parser.tokenize(lines[index]);
    if (tokens.length === 0) {
      continue;
    }
    const result = dispatch(world, tokens);
    if (result === null) {
      break;
    }
    process.stdout.write(result + "\n");
  }
  return 0;
}

if (require.main === module) {
  process.exit(main());
}

module.exports = { dispatch, numericArgs, main };
