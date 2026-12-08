"use strict";
const { isIdentifier, parseInteger } = require("./lexer");

const MODES = ["CAR", "BUS", "TRAIN", "BIKE", "WALK", "FERRY"];
const PENALTIES = { CAR: 500, BUS: 200, TRAIN: 100, BIKE: 0, WALK: 50, FERRY: 300 };
const BOUNDS = {
  distance: [1, 100000], duration: [1, 100000],
  cost: [0, 10000000], transfers: [0, 20]
};

function createRoute(id, origin, destination, distance, duration, cost, mode, transfers) {
  return { id, origin, destination, distance, duration, cost, mode, transfers };
}

function scoreRoute(route) {
  const raw = 10000 - 4 * route.duration - Math.floor(route.cost / 50) -
    180 * route.transfers - PENALTIES[route.mode];
  return Math.max(0, Math.min(10000, raw));
}

function parseRoute(tokens) {
  if (tokens.length !== 8) return null;
  const [id, origin, destination, km, minutes, cost, mode, transfers] = tokens;
  if (![id, origin, destination].every(isIdentifier)) return null;
  const numbers = [
    parseInteger(km, 1, 100000), parseInteger(minutes, 1, 100000),
    parseInteger(cost, 0, 10000000), parseInteger(transfers, 0, 20)
  ];
  if (numbers.some((value) => value === null) || !MODES.includes(mode)) {
    return null;
  }
  return createRoute(id, origin, destination, numbers[0], numbers[1], numbers[2], mode, numbers[3]);
}

function parseUpdate(tokens) {
  if (tokens.length < 2 || !isIdentifier(tokens[0])) return null;
  const fields = {};
  for (const token of tokens.slice(1)) {
    const split = token.indexOf("=");
    if (split < 1) return null;
    const key = token.slice(0, split);
    const raw = token.slice(split + 1);
    if (key in fields) return null;
    if (key === "mode") {
      if (!MODES.includes(raw)) return null;
      fields.mode = raw;
    } else if (key in BOUNDS) {
      const value = parseInteger(raw, BOUNDS[key][0], BOUNDS[key][1]);
      if (value === null) return null;
      fields[key] = value;
    } else {
      return null;
    }
  }
  return Object.keys(fields).length > 0 ? { id: tokens[0], fields } : null;
}

function applyUpdate(route, fields) {
  const fresh = Object.assign({}, route);
  for (const key of Object.keys(fields)) {
    const target = key === "distance" ? "distance" : key === "duration" ? "duration" : key;
    fresh[target] = fields[key];
  }
  return fresh;
}

module.exports = { MODES, BOUNDS, createRoute, scoreRoute, parseRoute, parseUpdate, applyUpdate };
