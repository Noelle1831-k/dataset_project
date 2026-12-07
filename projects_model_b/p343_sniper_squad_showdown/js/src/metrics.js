"use strict";

const search = require("./search");

function meanOf(values) {
  if (values.length === 0) {
    return 0;
  }
  let total = 0;
  for (const value of values) {
    total += value;
  }
  return Math.floor(total / values.length);
}

function computeSummary(registry) {
  const rows = registry.allRows();
  const total = rows.length;
  const counts = registry.statusCounts();
  const agg = registry.totals();
  const skills = [];
  const scores = [];
  for (const row of rows) {
    skills.push(row.skill);
    scores.push(row.score);
  }
  const best = registry.bestByScore();
  const bestId = best === null ? "NONE" : best.oid;
  return {
    total: total,
    ready: counts[0],
    deployed: counts[1],
    kia: counts[2],
    shots: agg[0],
    hits: agg[1],
    score: agg[2],
    meanSkill: meanOf(skills),
    medianScore: search.lowerMedian(scores),
    spread: search.spreadOf(scores),
    best: bestId,
  };
}

function renderStats(summary) {
  return [
    "OK STATS",
    "total=" + summary.total,
    "ready=" + summary.ready,
    "deployed=" + summary.deployed,
    "kia=" + summary.kia,
    "shots=" + summary.shots,
    "hits=" + summary.hits,
    "score=" + summary.score,
    "mean_skill=" + summary.meanSkill,
    "median_score=" + summary.medianScore,
    "spread=" + summary.spread,
    "best=" + summary.best,
  ].join(" ");
}

function renderQuery(row) {
  return "OK QUERY " + row.oid + " rifle=" + row.rifle +
    " status=" + row.status + " shots=" + row.shots +
    " hits=" + row.hits + " score=" + row.score;
}

function renderEngage(oid, hit, points, total) {
  return "OK ENGAGE " + oid + " hit=" + hit + " points=" + points +
    " total=" + total;
}

function renderRow(row) {
  return "ROW " + row.oid + " " + row.status + " " + row.skill +
    " " + row.score;
}

function renderFilterResult(rows) {
  return "OK FILTER " + rows.length;
}

function renderHistory(entries) {
  const lines = [];
  for (const entry of entries) {
    lines.push("HIST " + entry.seq + " " + entry.command + " " + entry.arg);
  }
  return lines;
}

function summarizeRatio(hits, shots) {
  if (shots <= 0) {
    return 0;
  }
  return Math.floor((hits * 10000) / shots);
}

module.exports = {
  meanOf,
  computeSummary,
  renderStats,
  renderQuery,
  renderEngage,
  renderRow,
  renderFilterResult,
  renderHistory,
  summarizeRatio,
};
