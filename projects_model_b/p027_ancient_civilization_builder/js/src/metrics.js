"use strict";

const {
  RES_KEYS,
  civScore,
  eraName,
  outputTotal,
  population,
  structureValue,
} = require("./domain");

function mean(values) {
  if (values.length === 0) {
    return 0;
  }
  let total = 0;
  for (const value of values) {
    total += value;
  }
  return Math.floor(total / values.length);
}

function median(sortedValues) {
  const n = sortedValues.length;
  if (n === 0) {
    return 0;
  }
  const mid = Math.floor(n / 2);
  if (n % 2 === 1) {
    return sortedValues[mid];
  }
  return Math.floor((sortedValues[mid - 1] + sortedValues[mid]) / 2);
}

function percentile(sortedValues, pct) {
  const n = sortedValues.length;
  if (n === 0) {
    return 0;
  }
  let rank = Math.floor((pct * n + 99) / 100) - 1;
  if (rank < 0) {
    rank = 0;
  }
  if (rank > n - 1) {
    rank = n - 1;
  }
  return sortedValues[rank];
}

function evaluateMetrics(values) {
  const ordered = values.slice().sort((a, b) => a - b);
  let total = 0;
  for (const value of ordered) {
    total += value;
  }
  return {
    count: ordered.length,
    sum: total,
    mean: mean(ordered),
    median: median(ordered),
    min: ordered.length === 0 ? 0 : ordered[0],
    max: ordered.length === 0 ? 0 : ordered[ordered.length - 1],
    p95: percentile(ordered, 95),
  };
}

function renderReport(state, items) {
  const values = [];
  let levelSum = 0;
  let valueSum = 0;
  for (const st of items) {
    values.push(outputTotal(st, state.era));
    levelSum += st.level;
    valueSum += structureValue(st);
  }
  const stats = evaluateMetrics(values);
  let head =
    "REPORT turn=" + state.turn +
    " era=" + eraName(state.era) +
    " structures=" + items.length +
    " population=" + population(items) +
    " happiness=" + state.happiness +
    " score=" + civScore(items, state);
  for (const key of RES_KEYS) {
    head += " " + key + "=" + state.res[key];
  }
  const metric =
    "METRIC count=" + stats.count +
    " output_sum=" + stats.sum +
    " output_mean=" + stats.mean +
    " output_median=" + stats.median +
    " output_min=" + stats.min +
    " output_max=" + stats.max +
    " output_p95=" + stats.p95 +
    " level_sum=" + levelSum +
    " value_sum=" + valueSum;
  return [head, metric];
}

module.exports = { mean, median, percentile, evaluateMetrics, renderReport };
