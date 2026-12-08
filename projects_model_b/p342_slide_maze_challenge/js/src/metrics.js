"use strict";

const { CLEARED, TRAPPED } = require("./domain");

function scoreParts(run) {
  // Decompose the score with integer-only arithmetic.
  const base = 100 * run.collected.size;
  const efficiency = Math.max(0, 300 - 4 * run.ticks);
  const completion = run.status === CLEARED ? 200 : 0;
  const penalty = run.status === TRAPPED ? 150 : 0;
  const total = Math.max(0, base + efficiency + completion - penalty);
  return { score: total, base, efficiency, completion, penalty };
}

function medianInt(values) {
  // Floor median without floating-point division.
  if (values.length === 0) {
    return 0;
  }
  const ordered = values.slice().sort((a, b) => a - b);
  const mid = Math.floor(ordered.length / 2);
  if (ordered.length % 2 === 1) {
    return ordered[mid];
  }
  return Math.floor((ordered[mid - 1] + ordered[mid]) / 2);
}

function percentileInt(values, percent) {
  // Nearest-rank integer percentile.
  if (values.length === 0) {
    return 0;
  }
  const ordered = values.slice().sort((a, b) => a - b);
  const index = Math.floor(((ordered.length - 1) * percent) / 100);
  return ordered[index];
}

function summarize(rows) {
  // Roll up visible leaderboard scores into count, mean, median and p90.
  const scores = rows.map((row) => row.score);
  if (scores.length === 0) {
    return { mean: 0, median: 0, p90: 0, count: 0 };
  }
  let total = 0;
  for (const value of scores) {
    total += value;
  }
  return {
    mean: Math.floor(total / scores.length),
    median: medianInt(scores),
    p90: percentileInt(scores, 90),
    count: scores.length,
  };
}

function formatHeader(rows) {
  const stats = summarize(rows);
  return `LEADERBOARD results=${stats.count} mean=${stats.mean} ` +
    `median=${stats.median} p90=${stats.p90}`;
}

function formatRow(rank, row) {
  return `${rank} id=${row.id} score=${row.score} ticks=${row.ticks} ` +
    `moves=${row.moves} stars=${row.stars}`;
}

module.exports = { scoreParts, medianInt, percentileInt, summarize, formatHeader, formatRow };
