"use strict";
// Statistical rollups and REPORT rendering for the route catalogue.

const { MODES } = require("./domain");
const { allowOnly } = require("./lexer");

function meanOf(values) {
  let total = 0;
  for (const value of values) total += value;
  return Math.floor(total / values.length);
}

function medianOf(values) {
  const ordered = values.slice().sort((a, b) => a - b);
  const middle = Math.floor(ordered.length / 2);
  if (ordered.length % 2 === 1) return ordered[middle];
  return Math.floor((ordered[middle - 1] + ordered[middle]) / 2);
}

function percentileOf(sortedValues, percent) {
  const count = sortedValues.length;
  let index = Math.floor((count * percent + 99) / 100) - 1;
  if (index < 0) index = 0;
  if (index > count - 1) index = count - 1;
  return sortedValues[index];
}

function evaluateMetrics(routes) {
  const costs = [];
  let overBudget = 0;
  const modeStats = {};
  for (const mode of MODES) modeStats[mode] = { count: 0, cost: 0 };
  for (const route of routes) {
    costs.push(route.cost);
    overBudget += route.over;
    modeStats[route.mode].count += 1;
    modeStats[route.mode].cost += route.cost;
  }
  const ordered = costs.slice().sort((a, b) => a - b);
  let total = 0;
  for (const value of costs) total += value;
  return {
    count: costs.length, total, mean: meanOf(costs), median: medianOf(costs),
    p90: percentileOf(ordered, 90), min: ordered[0], max: ordered[ordered.length - 1],
    overBudget, modeStats,
  };
}

function applyReport(engine, fields) {
  allowOnly(fields, []);
  const routes = engine.registry.allRoutes();
  if (routes.length === 0) return ["EMPTY REPORT"];
  const stats = evaluateMetrics(routes);
  const modes = [];
  for (const mode of MODES) {
    if (stats.modeStats[mode].count > 0) modes.push(mode + ":" + stats.modeStats[mode].count);
  }
  const head = "REPORT count=" + stats.count + " total_cost=" + stats.total +
    " mean_cost=" + stats.mean + " median_cost=" + stats.median +
    " p90_cost=" + stats.p90 + " min_cost=" + stats.min +
    " max_cost=" + stats.max + " over_budget=" + stats.overBudget +
    " modes=" + modes.join(",");
  const lines = [head];
  for (const mode of MODES) {
    const bucket = stats.modeStats[mode];
    if (bucket.count === 0) continue;
    lines.push("MODE " + mode + " count=" + bucket.count +
      " mean_cost=" + Math.floor(bucket.cost / bucket.count));
  }
  return lines;
}

module.exports = { evaluateMetrics, applyReport, meanOf, medianOf, percentileOf };
