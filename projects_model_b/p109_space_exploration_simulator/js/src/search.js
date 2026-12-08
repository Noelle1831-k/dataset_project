"use strict";

const { resolveField } = require("./domain");

function compareMetric(left, right, op) {
  if (op === "lt") return left < right;
  if (op === "le") return left <= right;
  if (op === "gt") return left > right;
  if (op === "ge") return left >= right;
  return left === right;
}

function filterPlanets(registry, field, op, value) {
  return registry.sortedPlanets().filter((planet) =>
    compareMetric(resolveField(planet, field), value, op));
}

function rankLeaderboard(registry, field, limit) {
  const ranked = registry.sortedPlanets();
  ranked.sort((left, right) => {
    const delta = resolveField(right, field) - resolveField(left, field);
    if (delta !== 0) return delta;
    if (left.pid < right.pid) return -1;
    return left.pid > right.pid ? 1 : 0;
  });
  return ranked.slice(0, limit);
}

function measureSpan(registry, field) {
  const values = registry.sortedPlanets().map((planet) =>
    resolveField(planet, field));
  if (values.length === 0) return { min: 0, max: 0 };
  return { min: Math.min(...values), max: Math.max(...values) };
}

module.exports = { compareMetric, filterPlanets, rankLeaderboard, measureSpan };
