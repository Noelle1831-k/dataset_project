"use strict";

const { parseIntToken, validMode } = require("./parser");
const { filterMode, integerSqrt, squaredDistance, manhattanDistance } = require("./query");

const SPEEDS = { bus: 20, train: 50, taxi: 35 };
const WAITS = { bus: 6, train: 4, taxi: 1 };

function parseCoordinate(token) {
  return parseIntToken(token, 10000);
}

function compareOptions(left, right) {
  if (left.score !== right.score) {
    return left.score - right.score;
  }
  if (left.fare !== right.fare) {
    return left.fare - right.fare;
  }
  if (left.id < right.id) {
    return -1;
  }
  if (left.id > right.id) {
    return 1;
  }
  return 0;
}

function rankOptions(store, xpos, ypos, mode) {
  const options = [];
  for (const vehicle of filterMode(store, mode)) {
    const distance = integerSqrt(squaredDistance(vehicle, xpos, ypos));
    options.push({ ...vehicle, score: vehicle.fare + 2 * distance, distance });
  }
  options.sort(compareOptions);
  return options;
}

function rankCommand(store, args) {
  if (args.length !== 4) {
    return "ERR SYNTAX";
  }
  const xpos = parseCoordinate(args[0]);
  const ypos = parseCoordinate(args[1]);
  if (xpos === null || ypos === null) {
    return "ERR ARG";
  }
  const mode = args[2];
  if (!validMode(mode, true)) {
    return "ERR MODE";
  }
  const limit = parseIntToken(args[3], 50);
  if (limit === null || limit < 1) {
    return "ERR ARG";
  }
  const selected = rankOptions(store, xpos, ypos, mode).slice(0, limit);
  const lines = ["RANK " + selected.length];
  for (const item of selected) {
    lines.push(`${item.id} ${item.mode} ${item.line} ${item.score} ${item.fare} ${item.distance} ${item.capacity}`);
  }
  return lines.join("\n");
}

function tripCandidates(store, sourceX, sourceY, destX, destY, mode, budget) {
  const candidates = [];
  for (const vehicle of filterMode(store, mode)) {
    const walk = manhattanDistance(vehicle.x, vehicle.y, sourceX, sourceY);
    const ride = manhattanDistance(vehicle.x, vehicle.y, destX, destY);
    const cost = vehicle.fare + 3 * walk + 5 * ride;
    if (cost > budget) {
      continue;
    }
    const eta = 3 * walk + Math.floor((12 * ride) / SPEEDS[vehicle.mode]) + WAITS[vehicle.mode];
    candidates.push({ ...vehicle, cost, eta, walk, ride });
  }
  candidates.sort((left, right) => {
    if (left.cost !== right.cost) {
      return left.cost - right.cost;
    }
    if (left.eta !== right.eta) {
      return left.eta - right.eta;
    }
    if (left.id < right.id) {
      return -1;
    }
    if (left.id > right.id) {
      return 1;
    }
    return 0;
  });
  return candidates;
}

function tripCommand(store, args) {
  if (args.length !== 6) {
    return "ERR SYNTAX";
  }
  const points = [];
  for (let index = 0; index < 4; index += 1) {
    points.push(parseCoordinate(args[index]));
  }
  if (points.some((value) => value === null)) {
    return "ERR ARG";
  }
  const mode = args[4];
  if (!validMode(mode, true)) {
    return "ERR MODE";
  }
  const budget = parseIntToken(args[5], 1000000);
  if (budget === null) {
    return "ERR ARG";
  }
  const candidates = tripCandidates(store, points[0], points[1], points[2], points[3], mode, budget);
  const selected = candidates.slice(0, 3);
  if (selected.length === 0) {
    return "NO_ROUTE";
  }
  const lines = ["TRIP " + selected.length];
  for (const item of selected) {
    lines.push(`${item.id} ${item.mode} ${item.line} ${item.cost} ${item.eta} ${item.walk} ${item.ride}`);
  }
  return lines.join("\n");
}

module.exports = { rankOptions, rankCommand, tripCandidates, tripCommand };
