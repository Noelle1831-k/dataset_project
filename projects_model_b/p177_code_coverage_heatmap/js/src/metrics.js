"use strict";

const domain = require("./domain");

function median(orderedValues) {
  const count = orderedValues.length;
  if (count === 0) return 0;
  const middle = Math.floor(count / 2);
  if (count % 2 === 1) return orderedValues[middle];
  return Math.floor((orderedValues[middle - 1] + orderedValues[middle]) / 2);
}

function p90(orderedValues) {
  if (orderedValues.length === 0) return 0;
  const index = Math.floor(((orderedValues.length - 1) * 90) / 100);
  return orderedValues[index];
}

function bucketCounts(records) {
  const counts = {
    [domain.HEAT_CRITICAL]: 0,
    [domain.HEAT_LOW]: 0,
    [domain.HEAT_MODERATE]: 0,
    [domain.HEAT_HIGH]: 0
  };
  records.forEach((record) => {
    counts[record.heat] += 1;
  });
  return counts;
}

function evaluateMetrics(records) {
  const values = records.map((record) => record.bps);
  const ordered = values.slice().sort((left, right) => left - right);
  let lines = 0;
  let covered = 0;
  records.forEach((record) => {
    lines += record.total;
    covered += record.covered;
  });
  const coverage = lines > 0 ? Math.floor((covered * domain.BPS_SCALE) / lines) : 0;
  const totalBps = values.reduce((total, value) => total + value, 0);
  const buckets = bucketCounts(records);
  return {
    files: records.length,
    lines,
    covered,
    coverageBps: coverage,
    meanBps: values.length > 0 ? Math.floor(totalBps / values.length) : 0,
    medianBps: median(ordered),
    p90Bps: p90(ordered),
    critical: buckets[domain.HEAT_CRITICAL],
    low: buckets[domain.HEAT_LOW],
    moderate: buckets[domain.HEAT_MODERATE],
    high: buckets[domain.HEAT_HIGH]
  };
}

function reportLine(summary) {
  return "REPORT files=" + summary.files + " lines=" + summary.lines +
    " covered=" + summary.covered + " coverage_bps=" + summary.coverageBps +
    " mean_bps=" + summary.meanBps + " median_bps=" + summary.medianBps +
    " p90_bps=" + summary.p90Bps + " critical=" + summary.critical +
    " low=" + summary.low + " moderate=" + summary.moderate +
    " high=" + summary.high;
}

module.exports = { median, p90, bucketCounts, evaluateMetrics, reportLine };
