"use strict";

const { WEIGHTS } = require("./domain");

function median(values) {
  if (values.length === 0) return 0;
  const ordered = values.slice().sort((a, b) => a - b);
  const middle = Math.floor(ordered.length / 2);
  if (ordered.length % 2 === 1) return ordered[middle];
  return Math.floor((ordered[middle - 1] + ordered[middle]) / 2);
}

function percentile90(values) {
  if (values.length === 0) return 0;
  const ordered = values.slice().sort((a, b) => a - b);
  const rank = Math.floor((90 * ordered.length + 99) / 100);
  return ordered[rank - 1];
}

function summarize(registry, revision) {
  const values = [];
  for (const record of registry.issues.values()) values.push(WEIGHTS[record.severity]);
  const total = values.reduce((sum, value) => sum + value, 0);
  return {
    files: registry.files.size, issues: values.length, risk: total,
    median: median(values), p90: percentile90(values),
    critical: values.filter((value) => value === 90).length, rev: revision,
  };
}

function renderSummary(summary) {
  return `REPORT files=${summary.files} issues=${summary.issues} risk=${summary.risk} median=${summary.median} p90=${summary.p90} critical=${summary.critical} rev=${summary.rev}`;
}

function renderInspect(record) {
  return `ISSUE ${record.id} file=${record.fileId} rule=${record.rule} severity=${record.severity} line=${record.line} weight=${WEIGHTS[record.severity]}`;
}

module.exports = { median, percentile90, summarize, renderSummary, renderInspect };
