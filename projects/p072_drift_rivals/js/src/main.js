"use strict";

// Command router and stdin -> stdout execution loop.

const fs = require("fs");
const parser = require("./parser");
const { World } = require("./store");
const { History } = require("./history");
const mutations = require("./mutations");
const query = require("./query");
const ranking = require("./ranking");
const analytics = require("./analytics");

function cmdInit(world, hist, args, out) {
  if (args.length !== 2) {
    return "BAD_SYNTAX";
  }
  const base = parser.toInt(args[0]);
  const segments = parser.toInt(args[1]);
  if (!parser.inRange(base, 1, 1000)) {
    return "BAD_ARG";
  }
  if (!parser.inRange(segments, 1, 64)) {
    return "RANGE";
  }
  world.init(base, segments);
  hist.clear();
  out.push("OK INIT base=" + base + " segments=" + segments);
  return null;
}

function cmdAdd(world, hist, args, out) {
  if (args.length !== 4) {
    return "BAD_SYNTAX";
  }
  const cid = parser.toInt(args[0]);
  if (!parser.inRange(cid, 1, 100000)) {
    return "BAD_ARG";
  }
  if (!parser.isName(args[1])) {
    return "BAD_ARG";
  }
  const grip = parser.toInt(args[2]);
  const power = parser.toInt(args[3]);
  if (!parser.inRange(grip, 1, 100) || !parser.inRange(power, 1, 100)) {
    return "RANGE";
  }
  if (world.find(cid) !== null) {
    return "DUP_ID";
  }
  hist.push(world.snapshot());
  world.addCar(cid, args[1], grip, power);
  out.push("OK ADD_CAR " + cid);
  return null;
}

function cmdRun(world, hist, args, out) {
  if (args.length !== 4) {
    return "BAD_SYNTAX";
  }
  const cid = parser.toInt(args[0]);
  if (cid === null) {
    return "BAD_ARG";
  }
  const car = world.find(cid);
  if (car === null) {
    return "NO_CAR";
  }
  const speed = parser.toInt(args[1]);
  const entry = parser.toInt(args[2]);
  const drift = parser.toInt(args[3]);
  if (!parser.inRange(speed, 1, 300)) {
    return "RANGE";
  }
  if (!parser.inRange(entry, 0, 100)) {
    return "RANGE";
  }
  if (!parser.inRange(drift, 0, 100)) {
    return "RANGE";
  }
  hist.push(world.snapshot());
  const result = mutations.simulateRun(world, car, speed, entry, drift);
  out.push("OK RUN " + cid + " score=" + result.score + " best=" + result.best
    + " damage=" + result.damage + " combo=" + result.combo);
  return null;
}

function cmdUpgrade(world, hist, args, out) {
  if (args.length !== 3) {
    return "BAD_SYNTAX";
  }
  const cid = parser.toInt(args[0]);
  if (cid === null) {
    return "BAD_ARG";
  }
  const car = world.find(cid);
  if (car === null) {
    return "NO_CAR";
  }
  const dg = parser.toInt(args[1]);
  const dp = parser.toInt(args[2]);
  if (!parser.inRange(dg, -10, 10) || !parser.inRange(dp, -10, 10)) {
    return "RANGE";
  }
  hist.push(world.snapshot());
  mutations.applyUpgrade(car, dg, dp);
  out.push("OK UPGRADE " + cid + " grip=" + car.grip + " power=" + car.power);
  return null;
}

function cmdUndo(world, hist, args, out) {
  if (args.length !== 1) {
    return "BAD_SYNTAX";
  }
  const k = parser.toInt(args[0]);
  if (!parser.inRange(k, 1, 2000)) {
    return "RANGE";
  }
  if (k > hist.depth()) {
    return "BAD_STATE";
  }
  hist.rollback(world, k);
  out.push("OK UNDO " + k);
  return null;
}

function cmdQuery(world, hist, args, out) {
  if (args.length === 2 && args[0] === "rank") {
    const limit = parser.toInt(args[1]);
    if (!parser.inRange(limit, 1, 100)) {
      return "LIMIT";
    }
    for (const line of query.listing(world, limit)) {
      out.push(line);
    }
    return null;
  }
  if (args.length !== 1) {
    return "BAD_SYNTAX";
  }
  const cid = parser.toInt(args[0]);
  if (cid === null) {
    return "BAD_ARG";
  }
  const line = query.lookupLine(world, cid);
  if (line === null) {
    return "NO_CAR";
  }
  out.push(line);
  return null;
}

function cmdRank(world, hist, args, out) {
  if (args.length !== 1) {
    return "BAD_SYNTAX";
  }
  const limit = parser.toInt(args[0]);
  if (!parser.inRange(limit, 1, 100)) {
    return "LIMIT";
  }
  for (const line of query.listing(world, limit)) {
    out.push(line);
  }
  return null;
}

function cmdStats(world, hist, args, out) {
  if (args.length !== 0) {
    return "BAD_SYNTAX";
  }
  const report = analytics.buildStats(world);
  out.push(analytics.statsLine(report));
  return null;
}

function cmdState(world, hist, args, out) {
  if (args.length !== 0) {
    return "BAD_SYNTAX";
  }
  out.push("STATE base=" + world.base + " segments=" + world.segments
    + " cars=" + world.count() + " runs=" + world.runs);
  for (const cid of world.orderedIds()) {
    out.push(query.carLine(world.cars[String(cid)]));
  }
  return null;
}

const HANDLERS = {
  INIT: cmdInit,
  ADD_CAR: cmdAdd,
  RUN: cmdRun,
  UPGRADE: cmdUpgrade,
  UNDO: cmdUndo,
  QUERY: cmdQuery,
  RANK: cmdRank,
  STATS: cmdStats,
  STATE: cmdState,
};

function dispatch(world, hist, tokens, out) {
  const name = tokens[0];
  if (name === "QUIT") {
    return "QUIT";
  }
  const key = Object.prototype.hasOwnProperty.call(HANDLERS, name) ? name : null;
  if (key === null) {
    out.push("ERR BAD_SYNTAX");
    return null;
  }
  if (!world.inited && name !== "INIT") {
    out.push("ERR NO_INIT");
    return null;
  }
  const code = HANDLERS[key](world, hist, tokens.slice(1), out);
  if (code !== null) {
    out.push("ERR " + code);
  }
  return null;
}

function runStream(text) {
  const world = new World();
  const hist = new History(2000);
  const lines = [];
  const raw = text.split("\n");
  for (const line of raw) {
    const tokens = parser.tokenize(line);
    if (tokens.length === 0) {
      continue;
    }
    const out = [];
    const status = dispatch(world, hist, tokens, out);
    for (const item of out) {
      lines.push(item);
    }
    if (status === "QUIT") {
      lines.push("OK BYE");
      break;
    }
  }
  return lines;
}

function main() {
  const data = fs.readFileSync(0, "utf8");
  const lines = runStream(data);
  const chunks = [];
  for (const line of lines) {
    chunks.push(line);
  }
  process.stdout.write(chunks.length > 0 ? chunks.join("\n") + "\n" : "");
  return 0;
}

main();
