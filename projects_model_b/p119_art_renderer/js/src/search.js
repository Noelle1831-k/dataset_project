"use strict";

const metrics = require("./metrics");

// Leaderboard selection with deterministic three-key ordering.
function resolveRanked(registry, limit) {
  const rows = [];
  const live = registry.liveLayers();
  for (let index = 0; index < live.length; index += 1) {
    rows.push({ value: metrics.evaluateScore(live[index]), layer: live[index] });
  }
  rows.sort((left, right) => {
    if (left.value !== right.value) {
      return right.value - left.value;
    }
    if (left.layer.strokes !== right.layer.strokes) {
      return right.layer.strokes - left.layer.strokes;
    }
    if (left.layer.id < right.layer.id) {
      return -1;
    }
    return left.layer.id > right.layer.id ? 1 : 0;
  });
  return rows.slice(0, limit);
}

function renderLeaderboard(registry, limit) {
  const rows = resolveRanked(registry, limit);
  const lines = [];
  let position = 1;
  const values = [];
  for (let index = 0; index < rows.length; index += 1) {
    const row = rows[index];
    values.push(row.value);
    lines.push(metrics.renderRankLine(position, row.layer, row.value));
    position += 1;
  }
  lines.push(metrics.renderRankFooter(metrics.evaluateAggregate(values)));
  return lines;
}

module.exports = { resolveRanked, renderLeaderboard };
