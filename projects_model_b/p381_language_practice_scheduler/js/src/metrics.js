"use strict";

const domain = require("./domain");

function medianValue(values) {
  const ordered = values.slice().sort((left, right) => left - right);
  const index = Math.floor((ordered.length - 1) / 2);
  return ordered[index];
}

function percentile90(values) {
  const ordered = values.slice().sort((left, right) => left - right);
  const index = Math.floor(((ordered.length - 1) * 90) / 100);
  return ordered[index];
}

function evaluateMetrics(items) {
  const count = items.length;
  let planned = 0;
  let actual = 0;
  let total = 0;
  let completed = 0;
  for (const item of items) {
    planned += item.minutes;
    actual += item.actual;
    total += item.score;
    if (item.status === domain.STATUS_COMPLETED) {
      completed += 1;
    }
  }
  const scores = items.map((item) => item.score);
  return {
    count,
    planned,
    actual,
    mean: Math.floor(total / count),
    median: medianValue(scores),
    p90: percentile90(scores),
    best: Math.max(...scores),
    completed,
  };
}

function renderReport(registry, lang) {
  const items = registry.byLang(lang);
  if (items.length === 0) {
    throw new domain.DomainError("EMPTY");
  }
  const stats = evaluateMetrics(items);
  return [
    "LANG " + lang + " COUNT " + stats.count,
    "MINUTES planned=" + stats.planned + " actual=" + stats.actual,
    "SCORE mean=" + stats.mean + " median=" + stats.median
      + " p90=" + stats.p90 + " best=" + stats.best,
    "STATUS completed=" + stats.completed
      + " planned=" + (stats.count - stats.completed),
  ];
}

module.exports = { medianValue, percentile90, evaluateMetrics, renderReport };
