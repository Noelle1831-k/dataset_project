"use strict";

const { provinceStatus } = require("./domain");

function summarizeScores(scores) {
  if (scores.length === 0) return { mean: 0, median: 0, p90: 0, total: 0 };
  const ordered = scores.slice().sort((left, right) => left - right);
  const count = ordered.length;
  const total = ordered.reduce((sum, value) => sum + value, 0);
  return {
    mean: Math.floor(total / count),
    median: ordered[Math.floor((count - 1) / 2)],
    p90: ordered[Math.floor(((count - 1) * 90) / 100)],
    total,
  };
}

function renderProvince(province) {
  return `PROVINCE id=${province.pid} owner=${province.owner} terrain=${province.terrain} ` +
    `garrison=${province.garrison} value=${province.value} status=${provinceStatus(province)}`;
}

function renderRank(position, row) {
  return `RANK rank=${position} owner=${row.owner} score=${row.score} ` +
    `provinces=${row.provinces} armies=${row.armies} ` +
    `strength=${row.strength} garrison=${row.garrison}`;
}

function reportHeader(totals, rankingCount, summary) {
  return `OK REPORT owners=${rankingCount} provinces=${totals[0]} armies=${totals[1]} ` +
    `mean_score=${summary.mean} median_score=${summary.median} p90_score=${summary.p90}`;
}

module.exports = { summarizeScores, renderProvince, renderRank, reportHeader };
