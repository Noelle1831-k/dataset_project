"use strict";

const query = require("./query");

function collectScores(s, hour) {
  const scores = [];
  for (const segment of s.allSegments()) {
    scores.push(query.predictScore(segment, hour));
  }
  return scores;
}

function integerMean(values) {
  let total = 0;
  for (const value of values) {
    total += value;
  }
  if (values.length === 0) {
    return 0;
  }
  return Math.floor(total / values.length);
}

function integerMedian(values) {
  const ordered = values.slice().sort((a, b) => a - b);
  const count = ordered.length;
  if (count === 0) {
    return 0;
  }
  if (count % 2 === 1) {
    return ordered[Math.floor(count / 2)];
  }
  const lower = ordered[count / 2 - 1];
  const upper = ordered[count / 2];
  return Math.floor((lower + upper) / 2);
}

function peakScore(values) {
  let peak = 0;
  for (const value of values) {
    if (value > peak) {
      peak = value;
    }
  }
  return peak;
}

function formatStats(s, hour) {
  const scores = collectScores(s, hour);
  const count = s.size();
  const mean = integerMean(scores);
  const peak = peakScore(scores);
  const median = integerMedian(scores);
  const fields = [
    String(count),
    String(s.obsTotal),
    String(s.incTotal),
    String(mean),
    String(peak),
    String(median),
  ];
  return "STATS " + fields.join(" ");
}

module.exports = { collectScores, integerMean, integerMedian, peakScore, formatStats };
