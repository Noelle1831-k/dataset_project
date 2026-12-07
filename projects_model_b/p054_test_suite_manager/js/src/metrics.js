"use strict";

const domain = require("./domain");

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

function median(values) {
  if (values.length === 0) {
    return 0;
  }
  const ordered = values.slice().sort((a, b) => a - b);
  const mid = Math.floor(ordered.length / 2);
  if (ordered.length % 2 === 1) {
    return ordered[mid];
  }
  return Math.floor((ordered[mid - 1] + ordered[mid]) / 2);
}

function percentile(values, pct) {
  if (values.length === 0) {
    return 0;
  }
  const ordered = values.slice().sort((a, b) => a - b);
  let rank = Math.floor((pct * ordered.length + 99) / 100) - 1;
  if (rank < 0) {
    rank = 0;
  }
  if (rank >= ordered.length) {
    rank = ordered.length - 1;
  }
  return ordered[rank];
}

function averageScore(cases) {
  if (cases.length === 0) {
    return 0;
  }
  let total = 0;
  for (const item of cases) {
    total += domain.caseScore(item);
  }
  return Math.floor(total / cases.length);
}

function formatSummary(suite, cases) {
  const counts = {};
  for (const status of domain.STATUS_WORDS) {
    counts[status] = 0;
  }
  for (const item of cases) {
    counts[item.status] += 1;
  }
  return `SUMMARY suite=${suite} taken=${cases.length} pass=${counts.PASS} fail=${counts.FAIL} ` +
    `skip=${counts.SKIP} block=${counts.BLOCK} pending=${counts.PENDING} score=${averageScore(cases)}`;
}

function formatReport(registry, ranking) {
  const counts = registry.statusCounts();
  const durations = registry.allCases().map((item) => item.durationMs);
  const lines = [`REPORT cases=${registry.total()} suites=${ranking.length} pass=${counts.PASS} ` +
    `fail=${counts.FAIL} skip=${counts.SKIP} block=${counts.BLOCK} pending=${counts.PENDING} ` +
    `mean=${mean(durations)} median=${median(durations)} p95=${percentile(durations, 95)} ` +
    `score=${averageScore(registry.allCases())}`];
  for (const row of ranking.slice(0, 5)) {
    lines.push(`SUITE ${row.name} cases=${row.count} score=${row.score}`);
  }
  return lines;
}

module.exports = { mean, median, percentile, averageScore, formatSummary, formatReport };
