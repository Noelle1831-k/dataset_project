"use strict";

const analytics = require("./analytics");
const {
  COST, MAX_BUDGET, MAX_DIM, MAX_LEVEL, formatErr, inRange, joinFields,
  parseIntStrict, parseType,
} = require("./parser");
const {
  MAX_BUILDINGS, ROAD_CODE, makeCity, placeBuilding, removeBuilding,
  roadDistances,
} = require("./store");

function doInit(tokens) {
  if (tokens.length !== 4) {
    return { city: null, text: formatErr("ARGS") };
  }
  const width = parseIntStrict(tokens[0]);
  const height = parseIntStrict(tokens[1]);
  const budget = parseIntStrict(tokens[2]);
  const tax = parseIntStrict(tokens[3]);
  if (width === null || height === null || budget === null || tax === null) {
    return { city: null, text: formatErr("ARGS") };
  }
  if (!inRange(width, 1, MAX_DIM) || !inRange(height, 1, MAX_DIM)) {
    return { city: null, text: formatErr("RANGE") };
  }
  if (!inRange(budget, 0, MAX_BUDGET) || !inRange(tax, 0, 10000)) {
    return { city: null, text: formatErr("RANGE") };
  }
  return {
    city: makeCity(width, height, budget, tax),
    text: joinFields(["OK", width, height, budget, tax]),
  };
}

function doBuild(city, tokens) {
  if (tokens.length < 3 || tokens.length > 4) {
    return formatErr("ARGS");
  }
  const btype = parseType(tokens[0]);
  if (btype < 0) {
    return formatErr("TYPE");
  }
  const x = parseIntStrict(tokens[1]);
  const y = parseIntStrict(tokens[2]);
  if (x === null || y === null) {
    return formatErr("ARGS");
  }
  let level = 1;
  if (tokens.length === 4) {
    level = parseIntStrict(tokens[3]);
    if (level === null) {
      return formatErr("ARGS");
    }
  }
  if (!inRange(x, 0, city.w - 1) || !inRange(y, 0, city.h - 1)) {
    return formatErr("RANGE");
  }
  if (!inRange(level, 1, MAX_LEVEL)) {
    return formatErr("RANGE");
  }
  if (btype === ROAD_CODE && level !== 1) {
    return formatErr("LEVEL");
  }
  if (city.grid[y * city.w + x] !== 0) {
    return formatErr("OCCUPIED");
  }
  if (city.buildings.length >= MAX_BUILDINGS) {
    return formatErr("CAP");
  }
  const cost = COST[btype] * level;
  if (city.budget < cost) {
    return formatErr("BUDGET");
  }
  city.budget = city.budget - cost;
  const item = placeBuilding(city, btype, x, y, level);
  return joinFields(["OK", item.id, cost, city.budget]);
}

function doUpgrade(city, tokens) {
  if (tokens.length !== 1) {
    return formatErr("ARGS");
  }
  const bid = parseIntStrict(tokens[0]);
  if (bid === null) {
    return formatErr("ARGS");
  }
  const item = city.buildings.find((one) => one.id === bid);
  if (item === undefined) {
    return formatErr("NOENT");
  }
  if (item.type === ROAD_CODE || item.level >= MAX_LEVEL) {
    return formatErr("LEVEL");
  }
  const nextLevel = item.level + 1;
  const cost = COST[item.type] * nextLevel;
  if (city.budget < cost) {
    return formatErr("BUDGET");
  }
  city.budget = city.budget - cost;
  item.level = nextLevel;
  return joinFields(["OK", bid, nextLevel, cost, city.budget]);
}

function doDemolish(city, tokens) {
  if (tokens.length !== 1) {
    return formatErr("ARGS");
  }
  const bid = parseIntStrict(tokens[0]);
  if (bid === null) {
    return formatErr("ARGS");
  }
  const item = city.buildings.find((one) => one.id === bid);
  if (item === undefined) {
    return formatErr("NOENT");
  }
  const refund = Math.floor(COST[item.type] * item.level / 2);
  city.budget = city.budget + refund;
  const removed = removeBuilding(city, bid);
  return joinFields(["OK", removed.id, refund, city.budget]);
}

function formatTick(city, values, net) {
  const fields = [
    "TICK", city.tick, "POP", values.pop, "JOBS", values.jobs,
    "EMP", values.emp, "HAP", values.happy, "REV", values.rev,
    "UPK", values.upk, "NET", net, "BUDGET", city.budget,
  ];
  return joinFields(fields);
}

function doStep(city, tokens) {
  let count = 1;
  if (tokens.length > 1) {
    return formatErr("ARGS");
  }
  if (tokens.length === 1) {
    count = parseIntStrict(tokens[0]);
    if (count === null) {
      return formatErr("ARGS");
    }
    if (!inRange(count, 1, 1000)) {
      return formatErr("RANGE");
    }
  }
  let line = "";
  for (let round = 0; round < count; round += 1) {
    const values = analytics.metrics(city, roadDistances(city));
    const net = values.rev - values.upk;
    city.budget = city.budget + net;
    if (city.budget < 0) {
      city.budget = 0;
    }
    city.totalRev = city.totalRev + values.rev;
    city.totalUpk = city.totalUpk + values.upk;
    city.tick = city.tick + 1;
    line = formatTick(city, values, net);
  }
  return line;
}

module.exports = { doInit, doBuild, doUpgrade, doDemolish, doStep, formatTick };
