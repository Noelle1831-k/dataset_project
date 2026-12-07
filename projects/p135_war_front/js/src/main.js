"use strict";

const fs = require("fs");
const parser = require("./parser");
const store = require("./store");
const mutations = require("./mutations");
const history = require("./history");
const query = require("./query");
const analytics = require("./analytics");

function handleInit(world, tokens) {
  const vals = parser.parseArgs(tokens, 3);
  if (vals === null) {
    return ["ERR ARGS"];
  }
  const gold = vals[0];
  const supply = vals[1];
  const limit = vals[2];
  let ok = parser.inRange(gold, 0, store.MAX_GOLD);
  ok = ok && parser.inRange(supply, 0, store.MAX_SUPPLY);
  ok = ok && parser.inRange(limit, 1, 1000);
  if (!ok) {
    return ["ERR RANGE"];
  }
  store.resetWorld(world, gold, supply, limit);
  return ["OK INIT " + gold + " " + supply + " " + limit];
}

function handleQuery(world, tokens) {
  if (tokens.length !== 3) {
    return ["ERR ARGS"];
  }
  const kind = tokens[1];
  const value = parser.parseInteger(tokens[2]);
  if (value === null) {
    return ["ERR ARGS"];
  }
  if (kind !== "SECTOR" && kind !== "TOP") {
    return ["ERR ARGS"];
  }
  return query.queryLines(world, kind, value);
}

function dispatch(world, tokens) {
  const cmd = tokens[0];
  if (cmd === "QUIT") {
    return null;
  }
  if (cmd === "INIT") {
    return handleInit(world, tokens);
  }
  if (!world.initialized) {
    return ["ERR STATE"];
  }
  if (cmd === "RECRUIT") {
    const vals = parser.parseArgs(tokens, 1);
    if (vals === null) {
      return ["ERR ARGS"];
    }
    return [mutations.recruit(world, vals[0])];
  }
  if (cmd === "DEPLOY") {
    const vals = parser.parseArgs(tokens, 2);
    if (vals === null) {
      return ["ERR ARGS"];
    }
    return [mutations.deploy(world, vals[0], vals[1])];
  }
  if (cmd === "STEP") {
    if (tokens.length !== 1) {
      return ["ERR ARGS"];
    }
    return [mutations.step(world)];
  }
  if (cmd === "UNDO") {
    if (tokens.length !== 1) {
      return ["ERR ARGS"];
    }
    const result = history.undo(world);
    if (result === null) {
      return ["ERR NO_UNDO"];
    }
    return ["OK UNDO " + result.depth + " " + result.turn];
  }
  if (cmd === "STATE") {
    if (tokens.length !== 1) {
      return ["ERR ARGS"];
    }
    return query.stateLines(world);
  }
  if (cmd === "STATS") {
    if (tokens.length !== 1) {
      return ["ERR ARGS"];
    }
    return analytics.statsLines(world);
  }
  if (cmd === "QUERY") {
    return handleQuery(world, tokens);
  }
  return ["ERR UNKNOWN"];
}

function run(input) {
  const world = store.createWorld();
  const lines = input.split(/\r?\n/);
  for (const raw of lines) {
    const tokens = parser.tokenize(raw);
    if (tokens.length === 0) {
      continue;
    }
    if (tokens[0] === "QUIT") {
      break;
    }
    const out = dispatch(world, tokens);
    if (out === null) {
      break;
    }
    for (const line of out) {
      console.log(line);
    }
  }
  return 0;
}

module.exports = { dispatch, run, handleInit, handleQuery };

const data = fs.readFileSync(0, "utf8");
run(data);
