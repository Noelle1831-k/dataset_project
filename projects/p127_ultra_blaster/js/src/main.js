"use strict";

const fs = require("fs");

const analytics = require("./analytics");
const history = require("./history");
const mutations = require("./mutations");
const parser = require("./parser");
const query = require("./query");
const ranking = require("./ranking");
const store = require("./store");

function opInit(ctx, args) {
  if (args.length !== 3) {
    return parser.fail("ARGS");
  }
  const width = parser.parseSector(args[0]);
  const height = parser.parseSector(args[1]);
  const fuel = parser.boundedUint(args[2], 0, store.FUEL_CAP);
  if (width === null || height === null || fuel === null) {
    return parser.fail("DOMAIN");
  }
  ctx.state = store.initState(width, height, fuel);
  history.clear(ctx.hist);
  return "OK INIT " + width + " " + height;
}

function dispatch(ctx, tokens) {
  const cmd = tokens[0].toUpperCase();
  const args = tokens.slice(1);
  const state = ctx.state;
  if (cmd === "INIT") {
    return [opInit(ctx, args), false];
  }
  if (cmd === "QUIT") {
    return ["", true];
  }
  if (state === null) {
    return [parser.fail("NO_INIT"), false];
  }
  if (cmd === "SPAWN") {
    return [mutations.opSpawn(state, ctx.hist, args), false];
  }
  if (cmd === "MOVE") {
    return [mutations.opMove(state, ctx.hist, args), false];
  }
  if (cmd === "FIRE") {
    return [mutations.opFire(state, ctx.hist, args), false];
  }
  if (cmd === "UPGRADE") {
    return [mutations.opUpgrade(state, ctx.hist, args), false];
  }
  if (cmd === "UNDO") {
    return [history.undo(ctx.hist, state), false];
  }
  if (cmd === "QUERY") {
    return [query.opQuery(state, args), false];
  }
  if (cmd === "RANK") {
    return [ranking.opRank(state, args), false];
  }
  if (cmd === "STATS") {
    return [analytics.opStats(state), false];
  }
  if (cmd === "STATE") {
    return [analytics.opState(state), false];
  }
  return [parser.fail("UNKNOWN"), false];
}

function run() {
  const data = fs.readFileSync(0, "utf8");
  const lines = data.split("\n");
  const out = [];
  const ctx = { state: null, hist: [] };
  for (let i = 0; i < lines.length; i += 1) {
    const tokens = parser.tokenize(lines[i]);
    if (tokens.length === 0) {
      continue;
    }
    const result = dispatch(ctx, tokens);
    if (result[1]) {
      break;
    }
    if (result[0] !== "") {
      out.push(result[0]);
    }
  }
  if (out.length > 0) {
    process.stdout.write(out.join("\n") + "\n");
  }
}

run();
