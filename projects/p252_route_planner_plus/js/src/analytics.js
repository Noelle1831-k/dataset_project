"use strict";

const { computeScore } = require("./ranking");

function statistics(store, mode) {
  const values = [];
  let total = 0;
  for (const rid of store.ids()) {
    const route = store.get(rid);
    if (mode === "*" || route.mode === mode) {
      const score = computeScore(route);
      values.push(score);
      total += score;
    }
  }
  const count = values.length;
  if (count === 0) {
    return { count: 0, sum: 0, mean: 0, median: 0, min: 0, max: 0 };
  }
  values.sort((a, b) => a - b);
  const mean = Math.floor(total / count);
  const median = values[Math.floor((count - 1) / 2)];
  return { count, sum: total, mean, median, min: values[0], max: values[count - 1] };
}

function statsLine(store, mode) {
  const result = statistics(store, mode);
  const fields = [result.count, result.sum, result.mean, result.median, result.min, result.max];
  return "STATS " + fields.join(" ");
}

module.exports = { statistics, statsLine };
