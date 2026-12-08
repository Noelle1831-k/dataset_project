"use strict";
const { MODES, scoreRoute } = require("./domain");
const { isIdentifier, parseInteger } = require("./lexer");
const { renderRoute, renderPlan } = require("./metrics");

const SORTS = ["score", "time", "cost", "distance", "id"];

function parseQuery(tokens) {
  const query = { sort: "score", limit: 5 };
  const seen = new Set();
  for (const token of tokens) {
    const split = token.indexOf("=");
    if (split < 1) return null;
    const key = token.slice(0, split);
    const raw = token.slice(split + 1);
    if (seen.has(key)) return null;
    seen.add(key);
    if (key === "origin" || key === "destination") {
      if (!isIdentifier(raw)) return null;
      query[key] = raw;
    } else if (key === "mode") {
      if (!MODES.includes(raw)) return null;
      query.mode = raw;
    } else if (key === "max_cost" || key === "max_time" || key === "min_distance") {
      const bounds = key === "max_cost" ? [0, 10000000] : [1, 100000];
      const value = parseInteger(raw, bounds[0], bounds[1]);
      if (value === null) return null;
      query[key] = value;
    } else if (key === "sort") {
      if (!SORTS.includes(raw)) return null;
      query.sort = raw;
    } else if (key === "limit") {
      const value = parseInteger(raw, 1, 50);
      if (value === null) return null;
      query.limit = value;
    } else {
      return null;
    }
  }
  return query;
}

function order(route, key) {
  if (key === "score") return [-scoreRoute(route), route.duration, route.cost, route.id];
  if (key === "time") return [route.duration, route.cost, route.id];
  if (key === "cost") return [route.cost, route.duration, route.id];
  if (key === "distance") return [route.distance, route.id];
  return [route.id];
}

function compareOrdered(left, right) {
  for (let index = 0; index < left.length; index += 1) {
    if (left[index] < right[index]) return -1;
    if (left[index] > right[index]) return 1;
  }
  return 0;
}

function matches(route, query) {
  if (query.origin !== undefined && route.origin !== query.origin) return false;
  if (query.destination !== undefined && route.destination !== query.destination) return false;
  if (query.mode !== undefined && route.mode !== query.mode) return false;
  if (query.max_cost !== undefined && route.cost > query.max_cost) return false;
  if (query.max_time !== undefined && route.duration > query.max_time) return false;
  if (query.min_distance !== undefined && route.distance < query.min_distance) return false;
  return true;
}

function filterRoutes(registry, tokens) {
  const query = parseQuery(tokens);
  if (query === null) return ["ERR BAD_ARG"];
  const rows = registry.values().filter((route) => matches(route, query));
  rows.sort((a, b) => compareOrdered(order(a, query.sort), order(b, query.sort)));
  const lines = rows.slice(0, query.limit).map(renderRoute);
  return lines.length > 0 ? lines : ["NONE"];
}

function planTrip(registry, tokens) {
  if (tokens.length !== 4 && tokens.length !== 5) return ["ERR SYNTAX"];
  const [origin, destination, budgetRaw, timeRaw] = tokens;
  const budget = parseInteger(budgetRaw, 0, 10000000);
  const maxMinutes = parseInteger(timeRaw, 1, 100000);
  const limit = tokens.length === 5 ? parseInteger(tokens[4], 1, 10) : 3;
  if (!isIdentifier(origin) || !isIdentifier(destination) ||
      budget === null || maxMinutes === null || limit === null) {
    return ["ERR BAD_ARG"];
  }
  const routes = registry.values().filter((route) =>
    route.origin === origin && route.destination === destination &&
    route.cost <= budget && route.duration <= maxMinutes);
  routes.sort((a, b) => compareOrdered(
    [-scoreRoute(a), a.duration, a.cost, a.id],
    [-scoreRoute(b), b.duration, b.cost, b.id]
  ));
  const lines = routes.slice(0, limit).map((route, index) => renderPlan(index + 1, route));
  return lines.length > 0 ? lines : ["NONE"];
}

module.exports = { parseQuery, filterRoutes, planTrip };
