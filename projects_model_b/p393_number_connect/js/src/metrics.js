"use strict";
// Integer statistical rollups and canonical leaderboard formatters.
const { pathLength } = require("./domain");

function sortedLengths(paths) {
  const vals = paths.map((path) => pathLength(path));
  vals.sort((a, b) => a - b);
  return vals;
}

function meanOf(vals) {
  if (!vals.length) return 0;
  let total = 0;
  for (const val of vals) total += val;
  return Math.floor(total / vals.length);
}

function medianOf(vals) {
  const count = vals.length;
  if (count === 0) return 0;
  const mid = Math.floor(count / 2);
  if (count % 2 === 1) return vals[mid];
  return Math.floor((vals[mid - 1] + vals[mid]) / 2);
}

function percentileOf(vals, pct) {
  const count = vals.length;
  if (count === 0) return 0;
  let rank = Math.floor((pct * count + 99) / 100);
  if (rank < 1) rank = 1;
  if (rank > count) rank = count;
  return vals[rank - 1];
}

function summarize(paths) {
  const lengths = sortedLengths(paths);
  let best = 0;
  for (const path of paths) {
    if (path.score > best) best = path.score;
  }
  return {
    paths: lengths.length,
    mean: meanOf(lengths),
    median: medianOf(lengths),
    p90: percentileOf(lengths, 90),
    best,
  };
}

function renderPath(path) {
  return `PATH head=${path.head} len=${pathLength(path)} score=${path.score}`;
}

function renderRows(paths) {
  return paths.map((path) => renderPath(path));
}

module.exports = { sortedLengths, meanOf, medianOf, percentileOf, summarize, renderPath, renderRows };
