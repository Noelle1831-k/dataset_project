"use strict";

const { STAGED, PLAYED } = require("./domain");

function coverageBasisPoints(played, cells) {
  return cells <= 0 ? 0 : Math.floor((played * 10000) / cells);
}

function evaluateMetrics(engine) {
  const coverage = coverageBasisPoints(
    engine.registry.playedCount(), engine.rows * engine.cols);
  let progress;
  if (engine.goal === 0) {
    progress = 10000;
  } else if (engine.score <= 0) {
    progress = 0;
  } else {
    progress = Math.min(10000, Math.floor((engine.score * 10000) / engine.goal));
  }
  return {
    score: engine.score,
    coverageBp: coverage,
    progressBp: progress,
    budgetUsed: engine.budget - engine.remaining,
    moves: engine.moves,
    goalMet: engine.score >= engine.goal ? 1 : 0,
  };
}

function formatEval(result) {
  return `OK EVAL score=${result.score} coverage_bp=${result.coverageBp} ` +
    `progress_bp=${result.progressBp} budget_used=${result.budgetUsed} ` +
    `moves=${result.moves} goal_met=${result.goalMet}`;
}

function medianValue(values) {
  const count = values.length;
  if (!count) {
    return 0;
  }
  const middle = Math.floor(count / 2);
  if (count % 2 === 1) {
    return values[middle];
  }
  return Math.floor((values[middle - 1] + values[middle]) / 2);
}

function percentileValue(values, percentile) {
  const count = values.length;
  if (!count) {
    return 0;
  }
  const rank = Math.floor((percentile * count + 99) / 100);
  const index = Math.max(0, Math.min(count - 1, rank - 1));
  return values[index];
}

function evaluateStats(engine) {
  const pieces = engine.registry.pieces();
  const values = pieces.map((piece) => piece.value).sort((a, b) => a - b);
  let total = 0;
  for (const value of values) {
    total += value;
  }
  return {
    pieces: values.length,
    staged: engine.registry.statusCount(STAGED),
    played: engine.registry.statusCount(PLAYED),
    mean: values.length ? Math.floor(total / values.length) : 0,
    median: medianValue(values),
    p90: percentileValue(values, 90),
    min: values.length ? values[0] : 0,
    max: values.length ? values[values.length - 1] : 0,
    score: engine.score,
    coverageBp: coverageBasisPoints(
      engine.registry.playedCount(), engine.rows * engine.cols),
  };
}

function formatStats(result) {
  return `OK STATS pieces=${result.pieces} staged=${result.staged} ` +
    `played=${result.played} mean_value=${result.mean} ` +
    `median_value=${result.median} p90_value=${result.p90} ` +
    `min_value=${result.min} max_value=${result.max} ` +
    `score=${result.score} coverage_bp=${result.coverageBp}`;
}

module.exports = {
  coverageBasisPoints,
  evaluateMetrics,
  formatEval,
  evaluateStats,
  formatStats,
};
