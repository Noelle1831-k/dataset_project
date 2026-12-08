"use strict";

const { levelFor } = require("./domain");

function integerMean(values) {
  if (!values.length) return 0;
  let total = 0;
  for (const value of values) total += value;
  return Math.floor(total / values.length);
}

function integerMedian(values) {
  if (!values.length) return 0;
  const ordered = values.slice().sort((a, b) => a - b);
  const middle = Math.floor(ordered.length / 2);
  if (ordered.length % 2 === 1) return ordered[middle];
  return Math.floor((ordered[middle - 1] + ordered[middle]) / 2);
}

function leadingColor(state) {
  let bestColor = 1;
  let bestCleared = state.cleared[1] || 0;
  for (let color = 2; color <= state.colors; color += 1) {
    const amount = state.cleared[color] || 0;
    if (amount > bestCleared) {
      bestColor = color;
      bestCleared = amount;
    }
  }
  return { color: bestColor, cleared: bestCleared };
}

function buildReport(state) {
  const gains = state.gains;
  const best = gains.length ? Math.max(...gains) : 0;
  const top = leadingColor(state);
  return "REPORT score=" + state.score + " moves=" + state.moves +
    " level=" + levelFor(state.score) + " total=" + state.totalCleared +
    " max_cascade=" + state.maxCascade + " avg=" + integerMean(gains) +
    " median=" + integerMedian(gains) + " best=" + best +
    " top_color=" + top.color + " top_cleared=" + top.cleared;
}

module.exports = { integerMean, integerMedian, leadingColor, buildReport };
