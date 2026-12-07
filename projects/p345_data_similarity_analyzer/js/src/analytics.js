"use strict";

function integerSqrt(value) {
  if (value <= 0) {
    return 0;
  }
  let root = Math.floor(Math.sqrt(value));
  while (root > 0 && root * root > value) {
    root -= 1;
  }
  while ((root + 1) * (root + 1) <= value) {
    root += 1;
  }
  return root;
}

function intersection(left, right) {
  let inter = 0;
  for (const token of left.keys()) {
    if (right.has(token)) {
      inter += 1;
    }
  }
  return inter;
}

function simScore(left, right, metric) {
  const leftCounts = left.tokenCounts();
  const rightCounts = right.tokenCounts();
  const inter = intersection(leftCounts, rightCounts);
  if (metric === "jaccard") {
    const union = leftCounts.size + rightCounts.size - inter;
    if (union === 0) {
      return 0;
    }
    return Math.floor((10000 * inter) / union);
  }
  if (metric === "dice") {
    const total = leftCounts.size + rightCounts.size;
    if (total === 0) {
      return 0;
    }
    return Math.floor((20000 * inter) / total);
  }
  if (metric === "cosine") {
    let dot = 0;
    let leftNorm = 0;
    let rightNorm = 0;
    for (const [token, count] of leftCounts) {
      leftNorm += count * count;
      if (rightCounts.has(token)) {
        dot += count * rightCounts.get(token);
      }
    }
    for (const count of rightCounts.values()) {
      rightNorm += count * count;
    }
    if (leftNorm === 0 || rightNorm === 0 || dot === 0) {
      return 0;
    }
    const numerator = 10000 * dot;
    return integerSqrt(Math.floor((numerator * numerator) / (leftNorm * rightNorm)));
  }
  return 0;
}

function buildStats(store) {
  const sizes = [];
  const globalTokens = new Set();
  let tokenTotal = 0;
  let empty = 0;
  for (const dsId of store.sortedIds()) {
    const dataset = store.get(dsId);
    const size = dataset.total();
    sizes.push(size);
    tokenTotal += size;
    if (size === 0) {
      empty += 1;
    }
    for (const token of dataset.tokens) {
      globalTokens.add(token);
    }
  }
  if (sizes.length === 0) {
    return ["STATS 0 0 0 0 0 0 0 0"];
  }
  sizes.sort((left, right) => left - right);
  const middle = sizes[Math.floor(sizes.length / 2)];
  return [
    "STATS " + sizes.length + " " + tokenTotal + " " + globalTokens.size + " " +
    Math.floor(tokenTotal / sizes.length) + " " + middle + " " + sizes[sizes.length - 1] +
    " " + sizes[0] + " " + empty,
  ];
}

module.exports = { integerSqrt, intersection, simScore, buildStats };
