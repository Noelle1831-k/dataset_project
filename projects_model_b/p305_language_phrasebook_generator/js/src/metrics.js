"use strict";

function masteryBp(correct, attempts) {
  if (attempts <= 0) return 0;
  return Math.floor((correct * 10000) / attempts);
}

function summarize(scores) {
  const ordered = scores.slice().sort((left, right) => left - right);
  if (ordered.length === 0) return { count: 0, mean: 0, median: 0, max: 0, min: 0 };
  let total = 0;
  for (const value of ordered) total += value;
  const middle = Math.floor(ordered.length / 2);
  const median = ordered.length % 2 === 1 ? ordered[middle] :
    Math.floor((ordered[middle - 1] + ordered[middle]) / 2);
  return {
    count: ordered.length,
    mean: Math.floor(total / ordered.length),
    median,
    max: ordered[ordered.length - 1],
    min: ordered[0]
  };
}

function summaryLine(scores) {
  const stats = summarize(scores);
  return "SUMMARY count=" + stats.count + " mean=" + stats.mean +
    " median=" + stats.median + " max=" + stats.max + " min=" + stats.min;
}

module.exports = { masteryBp, summarize, summaryLine };
