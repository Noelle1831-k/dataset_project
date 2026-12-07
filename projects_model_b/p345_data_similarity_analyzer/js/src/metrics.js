"use strict";

const { intersectionSize } = require("./domain");
const SCALE = 10000;

function jaccard(left, right) {
  const inter = intersectionSize(left, right);
  const union = left.tokens.length + right.tokens.length - inter;
  return union === 0 ? SCALE : Math.floor((inter * SCALE) / union);
}

function integerSqrt(value) {
  let low = 0;
  let high = 10000;
  while (low <= high) {
    const mid = Math.floor((low + high) / 2);
    if (mid * mid <= value) {
      low = mid + 1;
    } else {
      high = mid - 1;
    }
  }
  return low - 1;
}

function cosine(left, right) {
  const inter = intersectionSize(left, right);
  if (inter === 0 || left.tokens.length === 0 || right.tokens.length === 0) {
    return 0;
  }
  const numerator = SCALE * SCALE * inter * inter;
  const denominator = left.tokens.length * right.tokens.length;
  return integerSqrt(Math.floor(numerator / denominator));
}

function similarity(left, right, metric) {
  return metric === "cosine" ? cosine(left, right) : jaccard(left, right);
}

function summarize(scores) {
  const ordered = scores.slice().sort((a, b) => a - b);
  const count = ordered.length;
  if (count === 0) {
    return { count: 0, mean: 0, median: 0, p90: 0, outliers: 0 };
  }
  let total = 0;
  for (const value of ordered) {
    total += value;
  }
  const mean = Math.floor(total / count);
  let median = 0;
  if (count % 2 === 1) {
    median = ordered[Math.floor(count / 2)];
  } else {
    median = Math.floor((ordered[count / 2 - 1] + ordered[count / 2]) / 2);
  }
  const rank = Math.floor((90 * count + 99) / 100);
  const p90 = ordered[rank - 1];
  let outliers = 0;
  for (const value of ordered) {
    if (value + 2000 < mean) {
      outliers += 1;
    }
  }
  return { count, mean, median, p90, outliers };
}

module.exports = { SCALE, jaccard, cosine, integerSqrt, similarity, summarize };
