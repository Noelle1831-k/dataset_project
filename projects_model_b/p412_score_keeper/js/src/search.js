"use strict";

const { MAX_SCORE, MAX_TEAMS } = require("./domain");
const { parseInteger } = require("./lexer");
const { compareNames } = require("./registry");

const SORT_KEYS = ["name", "score", "ticks"];
const ORDERS = ["asc", "desc"];

function filterShape(args) {
  const allowed = ["min_score", "max_score", "sort", "order", "limit"];
  return Object.keys(args).every((key) => allowed.includes(key));
}

function compareFilterRows(left, right, sortKey, order) {
  if (sortKey === "name") {
    const cmp = compareNames(left.team, right.team);
    return order === "desc" ? -cmp : cmp;
  }
  const leftValue = sortKey === "score" ? left.score : left.ticks;
  const rightValue = sortKey === "score" ? right.score : right.ticks;
  const primary = order === "asc" ? leftValue - rightValue : rightValue - leftValue;
  if (primary !== 0) {
    return primary;
  }
  return compareNames(left.team, right.team);
}

function runFilter(repository, args) {
  if (!filterShape(args)) {
    return ["ERR ARG"];
  }
  const low = parseInteger(args.min_score === undefined ? "0" : args.min_score, 0, MAX_SCORE);
  const high = parseInteger(
    args.max_score === undefined ? String(MAX_SCORE) : args.max_score,
    0,
    MAX_SCORE
  );
  const limit = parseInteger(
    args.limit === undefined ? String(MAX_TEAMS) : args.limit,
    0,
    MAX_TEAMS
  );
  const sortKey = args.sort === undefined ? "name" : args.sort;
  const order = args.order === undefined ? "asc" : args.order;
  if (low === undefined || high === undefined || limit === undefined || low > high) {
    return ["ERR ARG"];
  }
  if (!SORT_KEYS.includes(sortKey) || !ORDERS.includes(order)) {
    return ["ERR ARG"];
  }
  const rows = repository
    .allTeams()
    .filter((team) => low <= team.score && team.score <= high)
    .sort((left, right) => compareFilterRows(left, right, sortKey, order));
  const visible = rows.slice(0, limit);
  const lines = visible.map(
    (team) =>
      "TEAM team=" + team.team + " score=" + team.score + " ticks=" + team.ticks + " updates=" + team.updates
  );
  lines.push("FILTER count=" + visible.length);
  return lines;
}

function runLeaderboard(repository, args) {
  if (!Object.keys(args).every((key) => key === "top")) {
    return ["ERR ARG"];
  }
  const top = parseInteger(args.top === undefined ? "3" : args.top, 1, MAX_TEAMS);
  if (top === undefined) {
    return ["ERR ARG"];
  }
  const rows = repository.allTeams().sort((left, right) => {
    if (left.score !== right.score) {
      return right.score - left.score;
    }
    if (left.ticks !== right.ticks) {
      return right.ticks - left.ticks;
    }
    return compareNames(left.team, right.team);
  });
  const visible = rows.slice(0, top);
  const lines = visible.map(
    (team, index) =>
      "RANK rank=" + (index + 1) + " team=" + team.team + " score=" + team.score + " ticks=" + team.ticks
  );
  lines.push("LEADERBOARD count=" + visible.length);
  return lines;
}

module.exports = { runFilter, runLeaderboard };
