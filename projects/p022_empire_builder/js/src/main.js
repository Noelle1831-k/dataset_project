"use strict";

const fs = require("fs");

const analytics = require("./analytics");
const history = require("./history");
const mutations = require("./mutations");
const parser = require("./parser");
const query = require("./query");
const store = require("./store");

function cmdInit(emp, hist, toks) {
  if (!parser.arity(toks, 4)) {
    return ["ERR SYNTAX"];
  }
  const gold = parser.parseBounded(toks[1], 0, parser.MAX_RESOURCE);
  const food = parser.parseBounded(toks[2], 0, parser.MAX_RESOURCE);
  const wood = parser.parseBounded(toks[3], 0, parser.MAX_RESOURCE);
  if (gold === null || food === null || wood === null) {
    return ["ERR ARG"];
  }
  hist.clear();
  const fresh = store.newEmpire(gold, food, wood);
  store.restore(emp, store.capture(fresh));
  return [`INIT ok gold=${emp.gold} food=${emp.food} wood=${emp.wood}`];
}

function cmdBuild(emp, hist, toks) {
  if (!parser.arity(toks, 3)) {
    return ["ERR SYNTAX"];
  }
  const btype = toks[1].toUpperCase();
  if (store.BUILDING_ORDER.indexOf(btype) < 0) {
    return ["ERR DOMAIN"];
  }
  const count = parser.parseBounded(toks[2], 1, parser.MAX_COUNT);
  if (count === null) {
    return ["ERR ARG"];
  }
  if (!mutations.affordableBuild(emp, btype, count)) {
    return ["ERR RESOURCE"];
  }
  hist.push(emp);
  return [mutations.applyBuild(emp, btype, count)];
}

function cmdTrain(emp, hist, toks) {
  if (!parser.arity(toks, 3)) {
    return ["ERR SYNTAX"];
  }
  const utype = toks[1].toUpperCase();
  if (store.UNIT_ORDER.indexOf(utype) < 0) {
    return ["ERR DOMAIN"];
  }
  const count = parser.parseBounded(toks[2], 1, parser.MAX_COUNT);
  if (count === null) {
    return ["ERR ARG"];
  }
  if (!mutations.affordableTrain(emp, utype, count)) {
    return ["ERR RESOURCE"];
  }
  hist.push(emp);
  return [mutations.applyTrain(emp, utype, count)];
}

function cmdRaid(emp, hist, toks) {
  if (!parser.arity(toks, 3)) {
    return ["ERR SYNTAX"];
  }
  const target = parser.parseName(toks[1]);
  if (target === null) {
    return ["ERR DOMAIN"];
  }
  const garrison = parser.parseBounded(toks[2], 1, parser.MAX_GARRISON);
  if (garrison === null) {
    return ["ERR ARG"];
  }
  hist.push(emp);
  return [mutations.applyRaid(emp, target, garrison)];
}

function cmdTick(emp, hist, toks) {
  if (!parser.arity(toks, 2)) {
    return ["ERR SYNTAX"];
  }
  const ticks = parser.parseBounded(toks[1], 1, parser.MAX_TICKS);
  if (ticks === null) {
    return ["ERR ARG"];
  }
  hist.push(emp);
  return [mutations.applyTick(emp, ticks)];
}

function cmdUndo(emp, hist, toks) {
  if (!parser.arity(toks, 1)) {
    return ["ERR SYNTAX"];
  }
  const remaining = hist.undo(emp);
  if (remaining === null) {
    return ["ERR EMPTY_HISTORY"];
  }
  return [`UNDO ok depth=${remaining}`];
}

function cmdQuery(emp, hist, toks) {
  if (toks.length < 2) {
    return ["ERR SYNTAX"];
  }
  const sub = toks[1].toUpperCase();
  if (sub === "BUILDINGS" && parser.arity(toks, 2)) {
    return query.buildings(emp);
  }
  if (sub === "UNITS" && parser.arity(toks, 2)) {
    return query.units(emp);
  }
  if (sub === "RES" && parser.arity(toks, 2)) {
    return query.resources(emp, hist.depth());
  }
  if (sub === "TOP" && parser.arity(toks, 3)) {
    const k = parser.parseBounded(toks[2], 1, 50);
    if (k === null) {
      return ["ERR ARG"];
    }
    return query.top(emp, k);
  }
  if (sub === "RANGE" && parser.arity(toks, 4)) {
    const low = parser.parseBounded(toks[2], 0, parser.MAX_COUNT);
    const high = parser.parseBounded(toks[3], 0, parser.MAX_COUNT);
    if (low === null || high === null) {
      return ["ERR ARG"];
    }
    if (low > high) {
      return ["ERR ARG"];
    }
    return query.inRange(emp, low, high);
  }
  return ["ERR SYNTAX"];
}

function cmdStats(emp, hist, toks) {
  if (!parser.arity(toks, 1)) {
    return ["ERR SYNTAX"];
  }
  return analytics.stats(emp, hist.depth());
}

function dispatch(emp, hist, toks) {
  const cmd = toks[0].toUpperCase();
  if (cmd === "QUIT") {
    return null;
  }
  if (cmd === "INIT") {
    return cmdInit(emp, hist, toks);
  }
  if (cmd === "BUILD") {
    return cmdBuild(emp, hist, toks);
  }
  if (cmd === "TRAIN") {
    return cmdTrain(emp, hist, toks);
  }
  if (cmd === "RAID") {
    return cmdRaid(emp, hist, toks);
  }
  if (cmd === "TICK") {
    return cmdTick(emp, hist, toks);
  }
  if (cmd === "UNDO") {
    return cmdUndo(emp, hist, toks);
  }
  if (cmd === "QUERY") {
    return cmdQuery(emp, hist, toks);
  }
  if (cmd === "STATS") {
    return cmdStats(emp, hist, toks);
  }
  return ["ERR SYNTAX"];
}

function main() {
  const emp = store.newEmpire(0, 0, 0);
  const hist = new history.History();
  const input = fs.readFileSync(0, "utf8");
  const rawLines = input.split("\n");
  for (const raw of rawLines) {
    const toks = parser.tokenize(raw);
    if (toks.length === 0) {
      continue;
    }
    const result = dispatch(emp, hist, toks);
    if (result === null) {
      break;
    }
    for (const row of result) {
      console.log(row);
    }
  }
  return 0;
}

if (require.main === module) {
  process.exitCode = main();
}

module.exports = { dispatch, cmdQuery, cmdInit, main };
