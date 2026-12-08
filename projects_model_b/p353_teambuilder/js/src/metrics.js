"use strict";

const { median } = require("./domain");

function calculateStatistics(values) {
  const size = values.length;
  if (size === 0) {
    return { count: 0, mean: 0, median: 0, p90: 0, top: 0, outliers: 0 };
  }
  const total = values.reduce((sum, value) => sum + value, 0);
  const mean = Math.floor(total / size);
  const ordered = values.slice().sort((left, right) => left - right);
  const rank = Math.floor((size * 9 + 9) / 10);
  const outliers = values.filter((value) => value > mean + 15).length;
  return {
    count: size, mean, median: median(ordered),
    p90: ordered[rank - 1], top: ordered[size - 1], outliers,
  };
}

function formatFilterHeader(stats) {
  return `OK FILTER count=${stats.count} mean_skill=${stats.mean} ` +
    `median_skill=${stats.median} p90_skill=${stats.p90} ` +
    `top_skill=${stats.top} outliers=${stats.outliers}`;
}

function formatAthleteRow(athlete) {
  return `ROW athlete=${athlete.id} team=${athlete.team} role=${athlete.role} ` +
    `skill=${athlete.skill} stamina=${athlete.stamina} salary=${athlete.salary}`;
}

function formatRankHeader(metric, count) {
  return `OK LEADERBOARD metric=${metric} count=${count}`;
}

function formatRankRow(position, teamId, value) {
  return `RANK pos=${position} team=${teamId} value=${value}`;
}

module.exports = {
  calculateStatistics, formatFilterHeader, formatAthleteRow,
  formatRankHeader, formatRankRow,
};
