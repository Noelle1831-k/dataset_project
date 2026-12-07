"use strict";

function meanValue(values) {
  if (values.length === 0) return 0;
  let total = 0;
  for (const value of values) {
    total += value;
  }
  return Math.floor(total / values.length);
}

function medianValue(values) {
  if (values.length === 0) return 0;
  const ordered = values.slice().sort((a, b) => a - b);
  const middle = Math.floor(ordered.length / 2);
  if (ordered.length % 2 === 1) return ordered[middle];
  return Math.floor((ordered[middle - 1] + ordered[middle]) / 2);
}

function nearestRankPercentile(values, percentile) {
  if (values.length === 0) return 0;
  const ordered = values.slice().sort((a, b) => a - b);
  const index = Math.floor(((ordered.length - 1) * percentile) / 100);
  return ordered[index];
}

function evaluateMetrics(players) {
  if (players.length === 0) {
    return { roster: 0, avgSkill: 0, medianSkill: 0, p90Skill: 0,
      avgScore: 0, topScore: 0, elite: 0 };
  }
  const skills = players.map((player) => player.skill);
  const scores = players.map((player) => player.score);
  let elite = 0;
  for (const score of scores) {
    if (score >= 80) elite += 1;
  }
  return {
    roster: players.length,
    avgSkill: meanValue(skills),
    medianSkill: medianValue(skills),
    p90Skill: nearestRankPercentile(skills, 90),
    avgScore: meanValue(scores),
    topScore: Math.max(...scores),
    elite,
  };
}

function renderReport(summary, budget, slots) {
  return `OK REPORT roster=${summary.roster} slots=${slots} budget=${budget} ` +
    `avg_skill=${summary.avgSkill} median_skill=${summary.medianSkill} ` +
    `p90_skill=${summary.p90Skill} avg_score=${summary.avgScore} ` +
    `top_score=${summary.topScore} elite=${summary.elite}`;
}

module.exports = { meanValue, medianValue, nearestRankPercentile, evaluateMetrics, renderReport };
