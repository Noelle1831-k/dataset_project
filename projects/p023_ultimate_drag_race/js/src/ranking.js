"use strict";

const parser = require("./parser");
const store = require("./store");

function orderKey(first, second) {
  if (first.best !== second.best) {
    return first.best - second.best;
  }
  if (first.id < second.id) {
    return -1;
  }
  if (first.id > second.id) {
    return 1;
  }
  return 0;
}

function collectRanked(cars) {
  const ranked = [];
  for (let i = 0; i < cars.length; i += 1) {
    if (cars[i].best > 0) {
      ranked.push(cars[i]);
    }
  }
  return ranked;
}

function doRank(state, args) {
  if (args.length !== 1) {
    return ["ERR SYNTAX"];
  }
  const limit = parser.parseRange(args[0], 1, store.MAX_CARS);
  if (limit === null) {
    return ["ERR ARG"];
  }
  const ranked = collectRanked(state.cars);
  if (ranked.length === 0) {
    return ["RANK EMPTY"];
  }
  ranked.sort(orderKey);
  const out = [];
  let shown = 0;
  for (let i = 0; i < ranked.length; i += 1) {
    if (shown >= limit) {
      break;
    }
    const car = ranked[i];
    shown += 1;
    out.push(
      "RANK " + shown + " " + car.id + " " + car.best + " " + car.wins + " " + car.races
    );
  }
  out.push("RANK END " + shown);
  return out;
}

module.exports = {
  orderKey,
  collectRanked,
  doRank,
};
