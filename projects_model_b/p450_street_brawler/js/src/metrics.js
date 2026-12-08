"use strict";
// Integer-only rollups and stable SUMMARY formatting.
function evaluateMetrics(fighters) {
  const items = fighters.slice();
  const totalScore = items.reduce((total, fighter) => total + fighter.score, 0);
  const active = items.filter((fighter) => fighter.status === "active").length;
  const scores = items.map((fighter) => fighter.score).sort((a, b) => a - b);
  let median = 0;
  if (scores.length > 0) {
    const middle = Math.floor(scores.length / 2);
    median = scores.length % 2 === 1
      ? scores[middle]
      : Math.floor((scores[middle - 1] + scores[middle]) / 2);
  }
  const mean = items.length === 0 ? 0 : Math.floor(totalScore / items.length);
  const maxScore = scores.length === 0 ? 0 : scores[scores.length - 1];
  return { totalScore, active, ko: items.length - active, mean, median, maxScore };
}

function summaryLine(fighters) {
  const stats = evaluateMetrics(fighters);
  return `SUMMARY count=${fighters.length} active=${stats.active} ko=${stats.ko} ` +
    `total_score=${stats.totalScore} mean_score=${stats.mean} ` +
    `median_score=${stats.median} max_score=${stats.maxScore}`;
}

module.exports = { evaluateMetrics, summaryLine };
