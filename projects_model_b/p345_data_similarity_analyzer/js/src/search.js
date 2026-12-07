"use strict";

const metrics = require("./metrics");

function compareDatasets(registry, leftId, rightId, metric) {
  const left = registry.get(leftId);
  const right = registry.get(rightId);
  if (left === undefined || right === undefined) {
    return null;
  }
  return metrics.similarity(left, right, metric);
}

function rankedRows(registry, targetId, metric, low = 0, high = 10000, limit = null) {
  const target = registry.get(targetId);
  if (target === undefined) {
    return null;
  }
  const rows = [];
  for (const name of registry.ids()) {
    if (name === targetId) {
      continue;
    }
    const score = metrics.similarity(target, registry.get(name), metric);
    if (low <= score && score <= high) {
      rows.push({ name, score });
    }
  }
  rows.sort((a, b) => (b.score - a.score) || (a.name < b.name ? -1 : a.name > b.name ? 1 : 0));
  return limit === null ? rows : rows.slice(0, limit);
}

function leaderboard(registry, targetId, metric, limit) {
  return rankedRows(registry, targetId, metric, 0, 10000, limit);
}

function filterRange(registry, targetId, metric, low, high) {
  return rankedRows(registry, targetId, metric, low, high, null);
}

function matrixRows(registry, metric) {
  const ids = registry.ids();
  const rows = [];
  for (const leftId of ids) {
    const left = registry.get(leftId);
    const scores = [];
    for (const rightId of ids) {
      scores.push(metrics.similarity(left, registry.get(rightId), metric));
    }
    rows.push({ name: leftId, scores });
  }
  return { ids, rows };
}

module.exports = { compareDatasets, rankedRows, leaderboard, filterRange, matrixRows };
