"use strict";

const { ROLES } = require("./domain");

function integerMean(values) {
  let total = 0;
  for (const value of values) {
    total += value;
  }
  return Math.floor(total / values.length);
}

function medianValue(values) {
  const ordered = values.slice().sort((a, b) => a - b);
  const size = ordered.length;
  if (size === 0) {
    return 0;
  }
  const middle = Math.floor(size / 2);
  if (size % 2 === 1) {
    return ordered[middle];
  }
  return Math.floor((ordered[middle - 1] + ordered[middle]) / 2);
}

function percentile90(values) {
  if (values.length === 0) {
    return 0;
  }
  const ordered = values.slice().sort((a, b) => a - b);
  const index = Math.min(Math.floor((ordered.length * 9) / 10), ordered.length - 1);
  return ordered[index];
}

function evaluateMetrics(colors) {
  const count = colors.length;
  const roles = {};
  for (const role of ROLES) {
    roles[role] = 0;
  }
  const lums = [];
  let scoreTotal = 0;
  for (const color of colors) {
    roles[color.role] += 1;
    lums.push(color.lum);
    scoreTotal += color.score;
  }
  return {
    count,
    roles,
    avgLum: lums.length ? integerMean(lums) : 0,
    medianLum: medianValue(lums),
    p90Lum: percentile90(lums),
    minLum: lums.length ? Math.min(...lums) : 0,
    maxLum: lums.length ? Math.max(...lums) : 0,
    avgScore: count ? Math.floor(scoreTotal / count) : 0,
  };
}

function renderReport(colors) {
  const stats = evaluateMetrics(colors);
  const lines = [`COUNT ${stats.count}`];
  for (const role of ROLES) {
    lines.push(`ROLE ${role} ${stats.roles[role]}`);
  }
  lines.push(
    `AVG_LUM ${stats.avgLum}`,
    `MEDIAN_LUM ${stats.medianLum}`,
    `P90_LUM ${stats.p90Lum}`,
    `MIN_LUM ${stats.minLum}`,
    `MAX_LUM ${stats.maxLum}`,
    `AVG_SCORE ${stats.avgScore}`,
  );
  return lines;
}

module.exports = { integerMean, medianValue, percentile90, evaluateMetrics, renderReport };
