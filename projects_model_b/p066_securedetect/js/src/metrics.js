"use strict";

const { scoreOf } = require("./domain");

function nearestRank(ordered, percentile) {
  const count = ordered.length;
  if (count === 0) {
    return 0;
  }
  let rank = Math.floor((percentile * count + 99) / 100);
  if (rank < 1) {
    rank = 1;
  }
  return ordered[rank - 1];
}

function summarize(values) {
  if (values.length === 0) {
    return { mean: 0, median: 0, p95: 0, max: 0, min: 0 };
  }
  const ordered = values.slice().sort((left, right) => left - right);
  let total = 0;
  for (const value of ordered) {
    total += value;
  }
  const count = ordered.length;
  return {
    mean: Math.floor(total / count),
    median: ordered[Math.floor((count - 1) / 2)],
    p95: nearestRank(ordered, 95),
    max: ordered[count - 1],
    min: ordered[0],
  };
}

function renderReport(registry) {
  const [total, open, mitigated, ignored, alerts] = registry.counts();
  const values = Object.keys(registry.records).map((ident) => scoreOf(registry.records[ident]));
  const stats = summarize(values);
  return `REPORT total=${total} open=${open} mitigated=${mitigated} ignored=${ignored} alerts=${alerts} mean=${stats.mean} median=${stats.median} p95=${stats.p95} max=${stats.max} min=${stats.min}`;
}

module.exports = { nearestRank, summarize, renderReport };
