"use strict";
// Integer statistics and canonical text formatting.

const domain = require("./domain");

function meanValue(values) {
  let total = 0;
  for (let i = 0; i < values.length; i += 1) total += values[i];
  return values.length === 0 ? 0 : Math.floor(total / values.length);
}

function medianValue(values) {
  if (values.length === 0) return 0;
  const ordered = values.slice().sort(function ascending(a, b) { return a - b; });
  const middle = Math.floor(ordered.length / 2);
  if (ordered.length % 2 === 1) return ordered[middle];
  return Math.floor((ordered[middle - 1] + ordered[middle]) / 2);
}

function percentile90(values) {
  if (values.length === 0) return 0;
  const ordered = values.slice().sort(function ascending(a, b) { return a - b; });
  let index = Math.floor((ordered.length * 9 + 9) / 10) - 1;
  if (index < 0) index = 0;
  if (index >= ordered.length) index = ordered.length - 1;
  return ordered[index];
}

function summarize(values) {
  const ordered = values.slice().sort(function ascending(a, b) { return a - b; });
  return {
    mean: meanValue(ordered),
    median: medianValue(ordered),
    p90: percentile90(ordered),
    min: ordered.length === 0 ? 0 : ordered[0],
    max: ordered.length === 0 ? 0 : ordered[ordered.length - 1],
  };
}

function reportLines(registry) {
  const counts = registry.statusCounts();
  const stats = summarize(registry.allScores());
  return [
    `REPORT total=${registry.size()} open=${counts[domain.STATUS_OPEN]} ` +
      `triaged=${counts[domain.STATUS_TRIAGED]} resolved=${counts[domain.STATUS_RESOLVED]} ` +
      `suppressed=${counts[domain.STATUS_SUPPRESSED]} alerts=${registry.getAlertCount()}`,
    `SCORE mean=${stats.mean} median=${stats.median} p90=${stats.p90} ` +
      `min=${stats.min} max=${stats.max}`,
  ];
}

function findingRow(finding) {
  return `ROW id=${finding.ident} asset=${finding.asset} category=${finding.category} ` +
    `severity=${finding.severity} confidence=${finding.confidence} score=${finding.score} ` +
    `status=${finding.status} alert=${finding.alert}`;
}

module.exports = { meanValue, medianValue, percentile90, summarize, reportLines, findingRow };
