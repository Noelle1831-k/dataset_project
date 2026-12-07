"use strict";
// Immutable route entities and exact travel/rank arithmetic.

const { CliError } = require("./lexer");

const MODE_SPEED = Object.freeze({ WALK: 80, BUS: 500, CAR: 750 });
const MODE_ORDER = Object.freeze(["WALK", "BUS", "CAR"]);
const DISTANCE_MAX = 10000000;
const COST_MAX = 1000000000;

function parseMode(raw) {
  const value = String(raw).toUpperCase();
  if (!Object.prototype.hasOwnProperty.call(MODE_SPEED, value)) {
    throw new CliError("BAD_ARGS");
  }
  return value;
}

function buildRoute(rid, mode, distance, traffic, cost) {
  if (distance < 1 || distance > DISTANCE_MAX || traffic < 0 || traffic > 100 || cost < 0 || cost > COST_MAX) {
    throw new CliError("BAD_ARGS");
  }
  return Object.freeze({ rid, mode: parseMode(mode), distance, traffic, cost });
}

function travelMinutes(route) {
  const congestion = 10000 + route.traffic * 50;
  return Math.floor((route.distance * congestion) / (MODE_SPEED[route.mode] * 10000));
}

function routeScore(route) {
  return travelMinutes(route) * 1000 + Math.floor(route.cost / 50);
}

function renderRoute(route, rank, head) {
  const prefix = head === undefined ? "ROUTE" : head;
  const parts = [prefix];
  if (rank !== undefined && rank !== null) {
    parts.push("rank=" + rank);
  }
  parts.push("id=" + route.rid, "mode=" + route.mode, "distance=" + route.distance,
    "traffic=" + route.traffic, "cost=" + route.cost,
    "minutes=" + travelMinutes(route), "score=" + routeScore(route));
  return parts.join(" ");
}

module.exports = { MODE_SPEED, MODE_ORDER, DISTANCE_MAX, COST_MAX, parseMode, buildRoute,
  travelMinutes, routeScore, renderRoute };
