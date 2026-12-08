"use strict";

const {
  decodeChoice, decodeIdent, decodeInt, ensureKeys,
} = require("./lexer");
const { METRICS, ROLES, SORTS, domainError, teamRating } = require("./domain");
const {
  calculateStatistics, formatAthleteRow, formatFilterHeader,
  formatRankHeader, formatRankRow,
} = require("./metrics");

function parseFilter(args) {
  ensureKeys(args, ["team", "role", "min_skill", "sort", "order", "limit"]);
  return {
    teamId: decodeIdent(args, "team", { def: "" }),
    role: decodeChoice(args, "role", ROLES, { required: false, def: null }),
    minSkill: decodeInt(args, "min_skill", { def: 0, low: 0, high: 100 }),
    sortKey: decodeChoice(args, "sort", SORTS, { required: false, def: "skill" }),
    order: decodeChoice(args, "order", ["asc", "desc"], { required: false, def: "desc" }),
    limit: decodeInt(args, "limit", { def: 10, low: 1, high: 100 }),
  };
}

function compareAthletes(left, right, sortKey, order) {
  const a = left[sortKey];
  const b = right[sortKey];
  let primary = a < b ? -1 : a > b ? 1 : 0;
  if (order === "desc") {
    primary = -primary;
  }
  if (primary !== 0) {
    return primary;
  }
  return left.id < right.id ? -1 : left.id > right.id ? 1 : 0;
}

function filterAthletes(registry, args) {
  const query = parseFilter(args);
  if (query.teamId && registry.team(query.teamId) === null) {
    throw domainError("NOT_FOUND");
  }
  const matches = [];
  for (const athlete of registry.allAthletes()) {
    if (query.teamId && athlete.team !== query.teamId) {
      continue;
    }
    if (query.role !== null && athlete.role !== query.role) {
      continue;
    }
    if (athlete.skill < query.minSkill) {
      continue;
    }
    matches.push(athlete);
  }
  matches.sort((left, right) => compareAthletes(left, right, query.sortKey, query.order));
  const selected = matches.slice(0, query.limit);
  const lines = [formatFilterHeader(calculateStatistics(selected.map((a) => a.skill)))];
  for (const athlete of selected) {
    lines.push(formatAthleteRow(athlete));
  }
  return lines;
}

function metricValue(registry, team, metric) {
  if (metric === "rating") {
    return teamRating(registry.roster(team));
  }
  if (metric === "wins") {
    return team.wins;
  }
  if (metric === "budget") {
    return team.budget;
  }
  return team.roster.length;
}

function leaderboard(registry, args) {
  ensureKeys(args, ["metric", "order", "limit"]);
  const metric = decodeChoice(args, "metric", METRICS);
  const order = decodeChoice(args, "order", ["asc", "desc"], { required: false, def: "desc" });
  const limit = decodeInt(args, "limit", { def: 10, low: 1, high: 100 });
  const entries = registry.allTeams().map((team) => ({
    team, value: metricValue(registry, team, metric),
  }));
  entries.sort((left, right) => {
    let primary = left.value < right.value ? -1 : left.value > right.value ? 1 : 0;
    if (order === "desc") {
      primary = -primary;
    }
    if (primary !== 0) {
      return primary;
    }
    return left.team.id < right.team.id ? -1 : left.team.id > right.team.id ? 1 : 0;
  });
  const selected = entries.slice(0, limit);
  const lines = [formatRankHeader(metric, selected.length)];
  selected.forEach((entry, index) => {
    lines.push(formatRankRow(index + 1, entry.team.id, entry.value));
  });
  return lines;
}

module.exports = { filterAthletes, leaderboard };
