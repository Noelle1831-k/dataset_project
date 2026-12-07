"use strict";

const { score } = require("./domain");

function compareId(left, right) {
  if (left < right) return -1;
  if (left > right) return 1;
  return 0;
}

function summarize(items) {
  if (items.length === 0) {
    return { count: 0, mean: 0, median: 0, p90: 0, outliers: 0, top: "-" };
  }
  const scores = items.map((entity) => score(entity)).sort((left, right) => left - right);
  const size = scores.length;
  let total = 0;
  for (const value of scores) total += value;
  const mean = Math.floor(total / size);
  let median;
  if (size % 2 === 1) median = scores[Math.floor(size / 2)];
  else median = Math.floor((scores[size / 2 - 1] + scores[size / 2]) / 2);
  const rank = Math.floor((9 * size + 9) / 10);
  const p90 = scores[rank - 1];
  const outlierLimit = Math.floor((mean * 3) / 2);
  const outliers = scores.filter((value) => value > outlierLimit).length;
  const ranked = items.slice().sort((left, right) => {
    const difference = score(right) - score(left);
    return difference !== 0 ? difference : compareId(left.id, right.id);
  });
  return { count: size, mean, median, p90, outliers, top: ranked[0].id };
}

function runReport(items) {
  const result = summarize(items);
  return ["REPORT count=" + result.count
    + " mean=" + result.mean
    + " median=" + result.median
    + " p90=" + result.p90
    + " outliers=" + result.outliers
    + " top=" + result.top];
}

module.exports = { summarize, runReport };
