"use strict";

const { quickScore } = require("./domain");

function meanOf(values) {
  let total = 0;
  for (const value of values) total += value;
  return values.length === 0 ? 0 : Math.floor(total / values.length);
}

function medianOf(sorted) {
  const count = sorted.length;
  if (count % 2 === 1) return sorted[Math.floor(count / 2)];
  return Math.floor((sorted[count / 2 - 1] + sorted[count / 2]) / 2);
}

function percentile90Of(sorted) {
  const count = sorted.length;
  const index = Math.floor((90 * count + 99) / 100) - 1;
  return sorted[index];
}

function evaluateMetrics(repository) {
  function report() {
    const entries = repository.all();
    const ratings = entries.map((entry) => entry.rating).sort((a, b) => a - b);
    const scores = entries.map(quickScore).sort((a, b) => a - b);
    const median = ratings.length > 0 ? medianOf(ratings) : 0;
    const p90 = ratings.length > 0 ? percentile90Of(ratings) : 0;
    return {
      lines: [`OK REPORT total=${entries.length} categories=${repository.categoryCount()}`
        + ` mean_rating=${meanOf(ratings)} median_rating=${median}`
        + ` p90_rating=${p90} mean_score=${meanOf(scores)}`],
      stop: false,
    };
  }
  return { report };
}

module.exports = { evaluateMetrics, meanOf, medianOf, percentile90Of };
