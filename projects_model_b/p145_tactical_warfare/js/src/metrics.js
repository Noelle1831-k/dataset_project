"use strict";

const { hasOnly } = require("./lexer");
const { buildLeaderboard, buildUnitsReport } = require("./search");

function createMetrics() {
  function compute(units) {
    const values = units.map(function (unit) { return unit.hp; }).sort(function (a, b) {
      return a - b;
    });
    const total = values.length;
    let active = 0;
    let sum = 0;
    for (const unit of units) {
      if (unit.status === "active") active += 1;
    }
    for (const value of values) sum += value;
    const average = total > 0 ? Math.floor(sum / total) : 0;
    const median = total > 0 ? values[Math.floor((total - 1) / 2)] : 0;
    const rank = total > 0 ? Math.floor((9 * total + 9) / 10) : 0;
    const p90 = total > 0 ? values[rank - 1] : 0;
    let outliers = 0;
    if (average > 0) {
      const cutoff = Math.floor(average / 2);
      for (const value of values) {
        if (value < cutoff) outliers += 1;
      }
    }
    return {
      total: total, active: active, dead: total - active, avg_hp: average,
      median_hp: median, p90_hp: p90, outliers: outliers
    };
  }

  function topSide(registry) {
    const blue = registry.totals.blue.score;
    const red = registry.totals.red.score;
    if (blue > red) return "blue";
    if (red > blue) return "red";
    return "tie";
  }

  function statsReport(registry, parsed) {
    if (!hasOnly(parsed, ["mode"])) return { lines: null, error: "SYNTAX" };
    const stats = compute(Array.from(registry.units.values()));
    const line = `STATS total=${stats.total} active=${stats.active} ` +
      `dead=${stats.dead} avg_hp=${stats.avg_hp} ` +
      `median_hp=${stats.median_hp} p90_hp=${stats.p90_hp} ` +
      `outliers=${stats.outliers} top_side=${topSide(registry)}`;
    return { lines: [line], error: null };
  }

  return { compute, topSide, statsReport };
}

function dispatchReport(registry, parsed) {
  const mode = parsed.value("mode");
  if (mode === undefined) return { lines: null, error: "SYNTAX" };
  if (mode === "units") return buildUnitsReport(registry, parsed);
  if (mode === "leaderboard") return buildLeaderboard(registry, parsed);
  if (mode === "stats") return createMetrics().statsReport(registry, parsed);
  return { lines: null, error: "ARG" };
}

module.exports = { createMetrics, dispatchReport };
