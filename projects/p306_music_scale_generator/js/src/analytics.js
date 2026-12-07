"use strict";

const { ROOT_MIN, ROOT_MAX } = require("./parser");

function computeStats(store) {
  const scales = store.allSorted();
  const count = scales.length;
  if (count === 0) {
    return [0, 0, 0, 0, 0, -1, 0];
  }
  let degreesTotal = 0;
  let spanSum = 0;
  const spans = [];
  const rootCounts = new Map();
  for (const scale of scales) {
    degreesTotal += scale.pattern.length;
    const span = scale.pattern[scale.pattern.length - 1];
    spanSum += span;
    spans.push(span);
    const tally = rootCounts.get(scale.root);
    if (tally === undefined) {
      rootCounts.set(scale.root, 1);
    } else {
      rootCounts.set(scale.root, tally + 1);
    }
  }
  const spanMean = Math.floor(spanSum / count);
  spans.sort((left, right) => left - right);
  let median = 0;
  if (count % 2 === 1) {
    median = spans[Math.floor(count / 2)];
  } else {
    median = Math.floor((spans[count / 2 - 1] + spans[count / 2]) / 2);
  }
  let topRoot = -1;
  let bestCount = 0;
  for (let root = ROOT_MIN; root <= ROOT_MAX; root += 1) {
    const tally = rootCounts.get(root);
    if (tally !== undefined && tally > bestCount) {
      bestCount = tally;
      topRoot = root;
    }
  }
  const topSpan = spans[count - 1];
  return [count, degreesTotal, spanSum, spanMean, median, topRoot, topSpan];
}

function cmdStats(store, tokens) {
  if (tokens.length !== 1) {
    return "ERR ARG";
  }
  const values = computeStats(store);
  const pieces = ["STATS"];
  for (const value of values) {
    pieces.push(String(value));
  }
  return pieces.join(" ");
}

module.exports = { computeStats, cmdStats };
