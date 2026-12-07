"use strict";
const { CliError } = require("./lexer");
const { scoreRoute } = require("./domain");
const { compareRoutes } = require("./search");
function median(values) {
  const ordered = values.slice().sort((left, right) => left - right);
  const size = ordered.length;
  if (size % 2 === 1) return ordered[Math.floor(size / 2)];
  const middle = Math.floor(size / 2);
  return Math.floor((ordered[middle - 1] + ordered[middle]) / 2);
}
function p90(values) {
  const ordered = values.slice().sort((left, right) => left - right);
  const index = (9 * ordered.length + 9) / 10 - 1;
  const safe = Math.max(0, Math.min(ordered.length - 1, Math.floor(index)));
  return ordered[safe];
}
function computeReport(registry, journal) {
  const routes = registry.allRoutes();
  if (routes.length === 0) throw new CliError("ERR_EMPTY");
  const fares = routes.map((route) => route.fare);
  const minutes = routes.map((route) => route.minutes);
  const total = fares.reduce((sum, value) => sum + value, 0);
  const best = routes.slice().sort((left, right) => {
    const delta = scoreRoute(right) - scoreRoute(left);
    return delta !== 0 ? delta : (left.id < right.id ? -1 : left.id > right.id ? 1 : 0);
  })[0];
  return { routes: routes.length, meanFare: Math.floor(total / routes.length),
    medianFare: median(fares), p90Minutes: p90(minutes),
    best: best.id, bestScore: scoreRoute(best), ops: journal.getDepth() };
}
function formatReport(report) {
  return "REPORT routes=" + report.routes + " mean_fare=" + report.meanFare
    + " median_fare=" + report.medianFare + " p90_minutes=" + report.p90Minutes
    + " best=" + report.best + " best_score=" + report.bestScore + " ops=" + report.ops;
}
module.exports = { computeReport, formatReport };
