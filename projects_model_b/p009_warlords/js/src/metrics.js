"use strict";
// Integer rollups and canonical filter/leaderboard rendering.
const { powerOf } = require("./domain");
const { sortedPowers } = require("./search");

function meanValue(values) {
  if (values.length === 0) {
    return 0;
  }
  let total = 0;
  for (const value of values) {
    total += value;
  }
  return Math.floor(total / values.length);
}

function medianValue(values) {
  if (values.length === 0) {
    return 0;
  }
  const ordered = values.slice().sort((a, b) => a - b);
  const middle = Math.floor(ordered.length / 2);
  if (ordered.length % 2 === 1) {
    return ordered[middle];
  }
  return Math.floor((ordered[middle - 1] + ordered[middle]) / 2);
}

function evaluateMetrics(entities) {
  const values = sortedPowers(entities);
  const total = values.length;
  const top = total === 0 ? 0 : values[total - 1];
  return {
    total,
    mean: meanValue(values),
    median: medianValue(values),
    top,
  };
}

function renderFilter(rows) {
  const lines = [`OK FILTER count=${rows.length}`];
  for (const entity of rows) {
    lines.push(`ROW id=${entity.ident} name=${entity.name} `
      + `terrain=${entity.terrain} power=${powerOf(entity)} `
      + `troops=${entity.troops} gold=${entity.gold}`);
  }
  return lines;
}

function renderLeaderboard(registry, rows) {
  const stats = evaluateMetrics(registry.activeEntries());
  const lines = [`OK LEADERBOARD count=${rows.length}`];
  let position = 1;
  for (const entity of rows) {
    lines.push(`RANK pos=${position} id=${entity.ident} name=${entity.name} `
      + `power=${powerOf(entity)} troops=${entity.troops} gold=${entity.gold}`);
    position += 1;
  }
  lines.push(`SUMMARY total=${stats.total} mean_power=${stats.mean} `
    + `median_power=${stats.median} top_power=${stats.top}`);
  return lines;
}

module.exports = {
  meanValue, medianValue, evaluateMetrics, renderFilter, renderLeaderboard,
};
