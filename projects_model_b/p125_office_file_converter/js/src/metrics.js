"use strict";

function median(values) {
  if (values.length === 0) return 0;
  const ordered = values.slice().sort((a, b) => a - b);
  const middle = Math.floor(ordered.length / 2);
  if (ordered.length % 2 === 1) return ordered[middle];
  return Math.floor((ordered[middle - 1] + ordered[middle]) / 2);
}

function percentile(values, percent) {
  if (values.length === 0) return 0;
  const ordered = values.slice().sort((a, b) => a - b);
  let rank = Math.floor((percent * ordered.length + 99) / 100);
  if (rank < 1) rank = 1;
  return ordered[rank - 1];
}

function renderRecord(record) {
  return `REC id=${record.id} kind=${record.kind} src=${record.src} dst=${record.dst} ` +
    `size=${record.size} priority=${record.priority} status=${record.status} ` +
    `score=${record.score} attempts=${record.attempts}`;
}

function renderMetrics(registry, journalDepth) {
  const records = registry.allRecords();
  const sizes = records.map((record) => record.size);
  const scores = records.map((record) => record.score);
  const counts = registry.statusCounts();
  const kinds = registry.kindCounts();
  const med = median(sizes);
  let outliers = 0;
  if (med > 0) outliers = sizes.filter((size) => size > 2 * med).length;
  let topKind = "none";
  let topCount = 0;
  Object.keys(kinds).sort().forEach((kind) => {
    if (kinds[kind] > topCount) {
      topKind = kind;
      topCount = kinds[kind];
    }
  });
  const total = sizes.reduce((sum, size) => sum + size, 0);
  const mean = sizes.length ? Math.floor(total / sizes.length) : 0;
  const avgScore = scores.length ? Math.floor(scores.reduce((a, b) => a + b, 0) / scores.length) : 0;
  const maxSize = sizes.length ? Math.max(...sizes) : 0;
  return `METRICS total=${records.length} queued=${counts.queued} converted=${counts.converted} ` +
    `failed=${counts.failed} total_kb=${total} mean_kb=${mean} median_kb=${med} ` +
    `p90_kb=${percentile(sizes, 90)} max_kb=${maxSize} avg_score=${avgScore} ` +
    `outlier_kb=${outliers} top_kind=${topKind} journal=${journalDepth}`;
}

module.exports = { median, percentile, renderRecord, renderMetrics };
