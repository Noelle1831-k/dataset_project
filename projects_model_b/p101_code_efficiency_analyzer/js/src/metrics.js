"use strict";

const { classify, efficiency, totalUnits, verdict } = require("./domain");

function renderRow(record) {
  return record.rid + " " + record.lang + " eff=" + efficiency(record) +
    " class=" + classify(record.time) + " time=" + record.time + " space=" + record.space;
}

function renderRank(position, record, metric, value) {
  return position + " " + record.rid + " " + metric + "=" + value +
    " eff=" + efficiency(record);
}

function renderReport(record) {
  const score = efficiency(record);
  return "REPORT " + record.rid + " lang=" + record.lang + " time=" + record.time +
    " space=" + record.space + " loops=" + record.loops + " depth=" + record.depth +
    " class=" + classify(record.time) + " eff=" + score +
    " total=" + totalUnits(record) + " verdict=" + verdict(score);
}

function median(sortedScores) {
  const count = sortedScores.length;
  if (count === 0) return 0;
  const middle = Math.floor(count / 2);
  if (count % 2 === 1) return sortedScores[middle];
  return Math.floor((sortedScores[middle - 1] + sortedScores[middle]) / 2);
}

function p90(sortedScores) {
  const count = sortedScores.length;
  if (count === 0) return 0;
  let index = Math.floor((90 * count + 99) / 100) - 1;
  if (index < 0) index = 0;
  if (index >= count) index = count - 1;
  return sortedScores[index];
}

function computeStats(records) {
  const scores = records.map(efficiency).sort((left, right) => left - right);
  const count = scores.length;
  let total = 0;
  let outliers = 0;
  for (const score of scores) {
    total += score;
    if (score < 4000) outliers += 1;
  }
  const mean = count > 0 ? Math.floor(total / count) : 0;
  return { count, mean, median: median(scores), p90: p90(scores), outliers };
}

function renderInspect(stats, registry, journal) {
  return "INSPECT count=" + stats.count + " mean_eff=" + stats.mean +
    " median_eff=" + stats.median + " p90_eff=" + stats.p90 +
    " outliers=" + stats.outliers + " mutations=" + registry.stats().mutations +
    " journal=" + journal.depth();
}

function renderFilterHeader(count) {
  return "FILTER count=" + count;
}

function renderBoardHeader(count, metric) {
  return "LEADERBOARD count=" + count + " metric=" + metric;
}

module.exports = {
  renderRow,
  renderRank,
  renderReport,
  median,
  p90,
  computeStats,
  renderInspect,
  renderFilterHeader,
  renderBoardHeader,
};
