"use strict";

// Integer statistical rollups and canonical report rendering.
const { score } = require("./domain");

function meanFloor(values) {
  if (values.length === 0) {
    return 0;
  }
  let total = 0;
  for (const value of values) {
    total += value;
  }
  return Math.floor(total / values.length);
}

function medianInt(values) {
  if (values.length === 0) {
    return 0;
  }
  const ordered = [...values].sort((left, right) => left - right);
  const middle = Math.floor(ordered.length / 2);
  if (ordered.length % 2 === 1) {
    return ordered[middle];
  }
  return Math.floor((ordered[middle - 1] + ordered[middle]) / 2);
}

function percentileNearestRank(values, percentile) {
  if (values.length === 0) {
    return 0;
  }
  const ordered = [...values].sort((left, right) => left - right);
  let rank = Math.floor((percentile * ordered.length + 99) / 100);
  rank = Math.max(1, Math.min(rank, ordered.length));
  return ordered[rank - 1];
}

function summarize(records) {
  const durations = records.map((record) => record.duration);
  const scores = records.map((record) => score(record));
  let totalDuration = 0;
  for (const value of durations) {
    totalDuration += value;
  }
  return {
    count: records.length,
    total_duration: totalDuration,
    avg_duration: meanFloor(durations),
    median_duration: medianInt(durations),
    p90_duration: percentileNearestRank(durations, 90),
    actions: records.reduce((total, record) => total + record.actions, 0),
    decisions: records.reduce((total, record) => total + record.decisions, 0),
    avg_score: meanFloor(scores),
  };
}

function bestRecord(records) {
  if (records.length === 0) {
    return undefined;
  }
  return [...records].sort((left, right) =>
    (score(right) - score(left)) || (left.id < right.id ? -1 : left.id > right.id ? 1 : 0)
  )[0];
}

function renderReport(records) {
  const stats = summarize(records);
  if (stats.count === 0) {
    return ["OK REPORT count=0"];
  }
  const lines = [
    `OK REPORT count=${stats.count} total_duration=${stats.total_duration} ` +
    `avg_duration=${stats.avg_duration} median_duration=${stats.median_duration} ` +
    `p90_duration=${stats.p90_duration} actions=${stats.actions} ` +
    `decisions=${stats.decisions} avg_score=${stats.avg_score}`,
  ];
  const best = bestRecord(records);
  if (best !== undefined) {
    lines.push(`TOP id=${best.id} score=${score(best)}`);
  }
  return lines;
}

module.exports = {
  meanFloor,
  medianInt,
  percentileNearestRank,
  summarize,
  bestRecord,
  renderReport,
};
