"use strict";

const domain = require("./domain");

function median(values) {
  if (values.length === 0) return 0;
  const ordered = values.slice().sort((left, right) => left - right);
  const middle = Math.floor(ordered.length / 2);
  if (ordered.length % 2 === 1) return ordered[middle];
  return Math.floor((ordered[middle - 1] + ordered[middle]) / 2);
}

function percentile(values, percent) {
  if (values.length === 0) return 0;
  const ordered = values.slice().sort((left, right) => left - right);
  let index = Math.floor((percent * ordered.length + 99) / 100) - 1;
  if (index < 0) index = 0;
  if (index >= ordered.length) index = ordered.length - 1;
  return ordered[index];
}

function compute(registry) {
  const records = registry.all();
  const tick = registry.getTick();
  if (records.length === 0) {
    return {
      total: 0, open: 0, resolved: 0, projects: 0, sum: 0, mean: 0,
      median: 0, p90: 0, max: 0, outliers: 0, tick,
    };
  }
  const scores = records.map((record) => domain.riskScore(record, tick));
  const total = records.length;
  let scoreSum = 0;
  for (const value of scores) scoreSum += value;
  const mean = Math.floor(scoreSum / total);
  let openCount = 0;
  let resolvedCount = 0;
  for (const record of records) {
    if (record.status === "OPEN") openCount += 1;
    else resolvedCount += 1;
  }
  const threshold = mean + 1500;
  let outliers = 0;
  for (const value of scores) if (value >= threshold) outliers += 1;
  return {
    total, open: openCount, resolved: resolvedCount, projects: registry.projectTotal(),
    sum: scoreSum, mean, median: median(scores), p90: percentile(scores, 90),
    max: Math.max(...scores), outliers, tick,
  };
}

function formatReport(stats) {
  return [`REPORT total=${stats.total} open=${stats.open} resolved=${stats.resolved} projects=${stats.projects} sum=${stats.sum} mean=${stats.mean} median=${stats.median} p90=${stats.p90} max=${stats.max} outliers=${stats.outliers} tick=${stats.tick}`];
}

function formatRecord(record, tick) {
  const score = domain.riskScore(record, tick);
  return [`RECORD id=${record.id} project=${record.project} module=${record.module} severity=${record.severity} status=${record.status} occurrences=${record.occurrences} msg=${record.msg} created=${record.created} updated=${record.updated} score=${score} band=${domain.riskBand(score)}`];
}

module.exports = { compute, formatRecord, formatReport, median, percentile };
