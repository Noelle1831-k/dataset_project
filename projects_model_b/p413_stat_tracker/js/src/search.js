"use strict";

const { scoreOf, metricValue } = require("./domain");
const {
  ParseError, checkKeys, parseUint, validateRole, validateSport,
} = require("./lexer");

const FILTER_SORTS = ["score", "id", "name", "goals", "assists", "saves"];
const ORDERS = ["asc", "desc"];
const LEADER_METRICS = ["score", "goals", "assists", "saves"];

function compareText(left, right) {
  if (left < right) {
    return -1;
  }
  if (left > right) {
    return 1;
  }
  return 0;
}

function has(args, key) {
  return Object.prototype.hasOwnProperty.call(args, key);
}

function comparePlayers(left, right, sortKey, order) {
  let primary = 0;
  if (sortKey === "id") {
    primary = compareText(left.pid, right.pid);
  } else if (sortKey === "name") {
    primary = compareText(left.name, right.name);
  } else {
    primary = metricValue(left, sortKey) - metricValue(right, sortKey);
  }
  if (primary !== 0) {
    return order === "desc" ? -primary : primary;
  }
  return compareText(left.pid, right.pid);
}

function filterPlayers(players, args) {
  checkKeys(args, ["sport", "role", "min_score", "max_score", "sort", "order", "limit"]);
  const sport = has(args, "sport") ? validateSport(args.sport) : null;
  const role = has(args, "role") ? validateRole(args.role) : null;
  const minimum = has(args, "min_score") ? parseUint(args.min_score, 10000000) : 0;
  const maximum = has(args, "max_score") ? parseUint(args.max_score, 10000000) : 10000000;
  if (minimum > maximum) {
    throw new ParseError("BAD_RANGE");
  }
  const sortKey = has(args, "sort") ? args.sort : "score";
  const order = has(args, "order") ? args.order : "desc";
  if (!FILTER_SORTS.includes(sortKey) || !ORDERS.includes(order)) {
    throw new ParseError("BAD_ARG");
  }
  const limit = has(args, "limit") ? parseUint(args.limit, 100) : 100;
  const matched = players.filter((player) => {
    if (sport !== null && player.sport !== sport) {
      return false;
    }
    if (role !== null && player.role !== role) {
      return false;
    }
    const score = scoreOf(player);
    return score >= minimum && score <= maximum;
  });
  matched.sort((left, right) => comparePlayers(left, right, sortKey, order));
  return { shown: matched.slice(0, limit), matched };
}

function buildLeaderboard(players, args) {
  checkKeys(args, ["sport", "metric", "limit"]);
  const sport = has(args, "sport") ? validateSport(args.sport) : null;
  const metric = has(args, "metric") ? args.metric : "score";
  if (!LEADER_METRICS.includes(metric)) {
    throw new ParseError("BAD_ARG");
  }
  const limit = has(args, "limit") ? parseUint(args.limit, 50) : 5;
  const pool = players.filter((player) => sport === null || player.sport === sport);
  pool.sort((left, right) => {
    const delta = metricValue(right, metric) - metricValue(left, metric);
    return delta !== 0 ? delta : compareText(left.pid, right.pid);
  });
  return { shown: pool.slice(0, limit), pool, metric };
}

module.exports = { filterPlayers, buildLeaderboard };
