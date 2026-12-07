"use strict";
// Predicate filtering, station-pair planning and top-K leaderboards.

const {
  allowOnly, hasAll, parseCode, parseMode, parseIntField, optionalText,
} = require("./lexer");

const N_DEFAULT = 10;
const N_MAX = 100;
const COST_MAX = 100000000;
const TIME_MAX = 1000000;

function rankCompare(a, b) {
  if (a.score !== b.score) return b.score - a.score;
  if (a.cost !== b.cost) return a.cost - b.cost;
  if (a.minutes !== b.minutes) return a.minutes - b.minutes;
  if (a.rid < b.rid) return -1;
  if (a.rid > b.rid) return 1;
  return 0;
}

function costCompare(a, b) {
  if (a.cost !== b.cost) return a.cost - b.cost;
  if (a.minutes !== b.minutes) return a.minutes - b.minutes;
  if (a.rid < b.rid) return -1;
  if (a.rid > b.rid) return 1;
  return 0;
}

function pickLimit(fields) {
  return parseIntField(fields, "n", 1, N_MAX, N_DEFAULT);
}

function itemLine(route) {
  return "id=" + route.rid + " mode=" + route.mode + " cost=" + route.cost +
    " time=" + route.minutes + " score=" + route.score;
}

function applyPlan(engine, fields) {
  allowOnly(fields, ["from", "to", "max_cost", "max_time", "n"]);
  hasAll(fields, ["from", "to"]);
  const origin = parseCode(fields, "from");
  const dest = parseCode(fields, "to");
  const maxCost = parseIntField(fields, "max_cost", 0, COST_MAX, COST_MAX);
  const maxTime = parseIntField(fields, "max_time", 0, TIME_MAX, TIME_MAX);
  const limit = pickLimit(fields);
  let picks = [];
  for (const route of engine.registry.allRoutes()) {
    if (route.origin !== origin || route.dest !== dest) continue;
    if (route.cost > maxCost || route.minutes > maxTime) continue;
    picks.push(route);
  }
  if (picks.length === 0) return ["EMPTY PLAN"];
  picks.sort(rankCompare);
  if (picks.length > limit) picks = picks.slice(0, limit);
  const lines = ["PLAN " + picks.length];
  picks.forEach((route, index) => {
    lines.push("PICK " + (index + 1) + " " + itemLine(route));
  });
  return lines;
}

function applyFilter(engine, fields) {
  allowOnly(fields, ["from", "to", "mode", "max_cost", "max_time", "min_score", "n"]);
  const origin = optionalText(fields, "from");
  const dest = optionalText(fields, "to");
  const mode = parseMode(fields, "mode", null);
  const maxCost = parseIntField(fields, "max_cost", 0, COST_MAX, COST_MAX);
  const maxTime = parseIntField(fields, "max_time", 0, TIME_MAX, TIME_MAX);
  const minScore = parseIntField(fields, "min_score", 0, 1000, 0);
  const limit = pickLimit(fields);
  let hits = [];
  for (const route of engine.registry.allRoutes()) {
    if (origin !== null && route.origin !== origin) continue;
    if (dest !== null && route.dest !== dest) continue;
    if (mode !== null && route.mode !== mode) continue;
    if (route.cost > maxCost || route.minutes > maxTime) continue;
    if (route.score < minScore) continue;
    hits.push(route);
  }
  if (hits.length === 0) return ["EMPTY FILTER"];
  hits.sort(costCompare);
  if (hits.length > limit) hits = hits.slice(0, limit);
  const lines = ["FILTER " + hits.length];
  for (const route of hits) lines.push("ITEM " + itemLine(route));
  return lines;
}

function applyLeaderboard(engine, fields) {
  allowOnly(fields, ["n", "mode", "from", "to"]);
  const limit = pickLimit(fields);
  const mode = parseMode(fields, "mode", null);
  const origin = optionalText(fields, "from");
  const dest = optionalText(fields, "to");
  let hits = [];
  for (const route of engine.registry.allRoutes()) {
    if (mode !== null && route.mode !== mode) continue;
    if (origin !== null && route.origin !== origin) continue;
    if (dest !== null && route.dest !== dest) continue;
    hits.push(route);
  }
  if (hits.length === 0) return ["EMPTY LEADERBOARD"];
  hits.sort(rankCompare);
  if (hits.length > limit) hits = hits.slice(0, limit);
  const lines = ["LEADERBOARD " + hits.length];
  hits.forEach((route, index) => {
    lines.push("RANK " + (index + 1) + " id=" + route.rid + " score=" + route.score +
      " cost=" + route.cost + " time=" + route.minutes);
  });
  return lines;
}

module.exports = { applyPlan, applyFilter, applyLeaderboard, rankCompare, costCompare };
