"use strict";

const { fail, decodeInt, requireArgs, validateLeague } = require("./lexer");
const { METRIC_NAMES } = require("./domain");

function checkMetric(value) {
  if (!METRIC_NAMES.includes(value)) fail("ARG", "metric");
  return value;
}

function filterTeams(registry, args) {
  const allowed = ["metric", "min", "max", "league"];
  requireArgs(args, ["metric", "min"]);
  for (const key of Object.keys(args)) {
    if (!allowed.includes(key)) fail("ARG", key);
  }
  const metric = checkMetric(args.metric);
  const low = decodeInt(args.min);
  if (low === undefined) fail("ARG", "min");
  let high;
  if (Object.prototype.hasOwnProperty.call(args, "max")) {
    high = decodeInt(args.max);
    if (high === undefined) fail("ARG", "max");
  }
  if (low < 0 || (high !== undefined && high < 0)) fail("RANGE", "bounds");
  let league;
  if (Object.prototype.hasOwnProperty.call(args, "league")) league = validateLeague(args.league);
  const rows = [];
  for (const team of registry.values()) {
    if (league !== undefined && team.league !== league) continue;
    const value = registry.rank(metric).find((row) => row.name === team.name).value;
    if (value >= low && (high === undefined || value <= high)) rows.push({ name: team.name, value });
  }
  rows.sort((left, right) => (right.value - left.value) || (left.name < right.name ? -1 : 1));
  const lines = [`FILTER metric=${metric} count=${rows.length}`];
  for (const row of rows) lines.push(`FILTERED team=${row.name} value=${row.value}`);
  return lines;
}

function leaderboard(registry, args) {
  const allowed = ["metric", "top"];
  requireArgs(args, allowed);
  for (const key of Object.keys(args)) {
    if (!allowed.includes(key)) fail("ARG", key);
  }
  const metric = checkMetric(args.metric);
  const top = decodeInt(args.top);
  if (top === undefined) fail("ARG", "top");
  if (top < 1 || top > 20) fail("RANGE", "top");
  const rows = registry.rank(metric).slice(0, top);
  const lines = [`LEADERBOARD metric=${metric} count=${rows.length}`];
  rows.forEach((row, index) => {
    lines.push(`RANK pos=${index + 1} team=${row.name} value=${row.value}`);
  });
  return lines;
}

module.exports = { filterTeams, leaderboard };
