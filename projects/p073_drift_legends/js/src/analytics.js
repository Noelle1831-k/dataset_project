"use strict";

const query = require("./query");

function emptyStats() {
  return {
    runs: 0,
    total: 0,
    mean: 0,
    median: 0,
    max: 0,
    min: 0,
    topCombo: 0,
    cars: 0,
    tracks: 0,
  };
}

function computeStats(runs) {
  const stats = emptyStats();
  const count = runs.length;
  if (count === 0) {
    return stats;
  }
  const scores = [];
  let topCombo = 0;
  for (const run of runs) {
    scores.push(run.score);
    if (run.maxCombo > topCombo) {
      topCombo = run.maxCombo;
    }
  }
  scores.sort((left, right) => left - right);
  const total = query.totalScore(runs);
  const middle = Math.floor(count / 2);
  let median = scores[middle];
  if (count % 2 === 0) {
    median = Math.floor((scores[middle - 1] + scores[middle]) / 2);
  }
  stats.runs = count;
  stats.total = total;
  stats.mean = Math.floor(total / count);
  stats.median = median;
  stats.max = scores[scores.length - 1];
  stats.min = scores[0];
  stats.topCombo = topCombo;
  stats.cars = query.collectIds(runs, "car").length;
  stats.tracks = query.collectIds(runs, "track").length;
  return stats;
}

function formatStats(stats) {
  return (
    "STATS runs=" + stats.runs +
    " total=" + stats.total +
    " mean=" + stats.mean +
    " median=" + stats.median +
    " max=" + stats.max +
    " min=" + stats.min +
    " top_combo=" + stats.topCombo +
    " cars=" + stats.cars +
    " tracks=" + stats.tracks
  );
}

module.exports = { emptyStats, computeStats, formatStats };
