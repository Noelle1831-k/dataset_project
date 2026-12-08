"use strict";

function nearestRank(values, numerator, denominator) {
  if (values.length === 0) {
    return 0;
  }
  let rank = Math.floor((values.length * numerator + denominator - 1) / denominator);
  if (rank < 1) {
    rank = 1;
  }
  if (rank > values.length) {
    rank = values.length;
  }
  return values[rank - 1];
}

function evaluateMetrics(teams, history) {
  if (teams.length === 0) {
    return {
      teams: 0,
      updates: 0,
      score_sum: 0,
      score_mean: 0,
      score_median: 0,
      score_p90: 0,
      outliers: 0,
      ticks_sum: 0,
      ticks_mean: 0,
      spread: 0,
      history,
    };
  }
  const scores = teams.map((team) => team.score).sort((left, right) => left - right);
  let totalScore = 0;
  let totalTicks = 0;
  let totalUpdates = 0;
  for (const team of teams) {
    totalScore += team.score;
    totalTicks += team.ticks;
    totalUpdates += team.updates;
  }
  const meanScore = Math.floor(totalScore / teams.length);
  const medianScore = scores[Math.floor((scores.length - 1) / 2)];
  const p90Score = nearestRank(scores, 90, 100);
  let outliers = 0;
  for (const score of scores) {
    if (score > p90Score) {
      outliers += 1;
    }
  }
  return {
    teams: teams.length,
    updates: totalUpdates,
    score_sum: totalScore,
    score_mean: meanScore,
    score_median: medianScore,
    score_p90: p90Score,
    outliers,
    ticks_sum: totalTicks,
    ticks_mean: Math.floor(totalTicks / teams.length),
    spread: scores[scores.length - 1] - scores[0],
    history,
  };
}

function renderReport(stats) {
  const order = [
    "teams",
    "updates",
    "score_sum",
    "score_mean",
    "score_median",
    "score_p90",
    "outliers",
    "ticks_sum",
    "ticks_mean",
    "spread",
    "history",
  ];
  const fields = ["REPORT"];
  for (const key of order) {
    fields.push(key + "=" + stats[key]);
  }
  return [fields.join(" ")];
}

module.exports = { nearestRank, evaluateMetrics, renderReport };
