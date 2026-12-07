"use strict";

const { Strategy } = require("./store");
const { parseIntStrict, inRange, validName } = require("./parser");

const FROZEN_GAMES = 500;
const POWER_MAX = 10000;

function clampPower(value) {
  if (value < 0) {
    return 0;
  }
  if (value > POWER_MAX) {
    return POWER_MAX;
  }
  return value;
}

function addStrategy(store, history, argv) {
  if (argv.length !== 4) {
    return "ERR ARG";
  }
  const sid = parseIntStrict(argv[0]);
  const lane = parseIntStrict(argv[2]);
  const power = parseIntStrict(argv[3]);
  const name = argv[1];
  if (!inRange(sid, 1, 1000000)) {
    return "ERR ARG";
  }
  if (!inRange(lane, 0, store.lanes - 1)) {
    return "ERR ARG";
  }
  if (!inRange(power, 0, POWER_MAX)) {
    return "ERR ARG";
  }
  if (!validName(name)) {
    return "ERR ARG";
  }
  if (store.has(sid)) {
    return "ERR DUP_ID";
  }
  if (store.count() >= store.capacity) {
    return "ERR CAPACITY";
  }
  const strat = new Strategy(sid, name, lane, power);
  history.push("A", strat.snapshot());
  store.insert(strat);
  return "OK ADD " + sid;
}

function moveStrategy(store, history, argv) {
  if (argv.length !== 4) {
    return "ERR ARG";
  }
  const sid = parseIntStrict(argv[0]);
  const lane = parseIntStrict(argv[1]);
  const delta = parseIntStrict(argv[2]);
  const turns = parseIntStrict(argv[3]);
  if (!inRange(sid, 1, 1000000)) {
    return "ERR ARG";
  }
  if (lane === null || delta === null || turns === null) {
    return "ERR ARG";
  }
  const strat = store.get(sid);
  if (strat === undefined) {
    return "ERR NO_ID";
  }
  if (strat.games >= FROZEN_GAMES) {
    return "ERR FROZEN";
  }
  if (!inRange(lane, 0, store.lanes - 1)) {
    return "ERR ARG";
  }
  if (!inRange(delta, -POWER_MAX, POWER_MAX)) {
    return "ERR ARG";
  }
  if (!inRange(turns, 0, 1000)) {
    return "ERR ARG";
  }
  history.push("M", strat.snapshot());
  const sourceLane = strat.lane;
  strat.lane = lane;
  strat.power = clampPower(strat.power + delta);
  strat.turns += turns;
  strat.games += 1;
  const won = strat.power >= 5000 && lane !== sourceLane;
  if (won) {
    strat.wins += 1;
  }
  return "OK MOVE " + sid + " " + (won ? "win" : "loss") + " " + strat.power;
}

function deleteStrategy(store, history, argv) {
  if (argv.length !== 1) {
    return "ERR ARG";
  }
  const sid = parseIntStrict(argv[0]);
  if (!inRange(sid, 1, 1000000)) {
    return "ERR ARG";
  }
  const strat = store.get(sid);
  if (strat === undefined) {
    return "ERR NO_ID";
  }
  history.push("D", strat.snapshot());
  store.remove(sid);
  return "OK DEL " + sid;
}

module.exports = { FROZEN_GAMES, POWER_MAX, clampPower, addStrategy, moveStrategy, deleteStrategy };
