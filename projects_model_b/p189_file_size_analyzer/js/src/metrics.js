"use strict";

const { describe } = require("./domain");

function mean(total, count) {
  if (count === 0) return 0;
  return Math.floor(total / count);
}

function median(sortedSizes) {
  const n = sortedSizes.length;
  if (n === 0) return 0;
  if (n % 2 === 1) return sortedSizes[Math.floor(n / 2)];
  const left = sortedSizes[n / 2 - 1];
  const right = sortedSizes[n / 2];
  return Math.floor((left + right) / 2);
}

function p90(sortedSizes) {
  const n = sortedSizes.length;
  if (n === 0) return 0;
  const index = Math.floor((9 * n + 9) / 10) - 1;
  return sortedSizes[index];
}

function summarize(records) {
  const sizes = records.map((record) => record.size);
  sizes.sort((left, right) => left - right);
  let total = 0;
  for (const size of sizes) total += size;
  const count = sizes.length;
  const maximum = count ? sizes[count - 1] : 0;
  return { count, total, mean: mean(total, count),
    median: median(sizes), p90: p90(sizes), max: maximum };
}

function reportLine(records) {
  const stats = summarize(records);
  return "REPORT count=" + stats.count + " total=" + stats.total +
    " mean=" + stats.mean + " median=" + stats.median +
    " p90=" + stats.p90 + " max=" + stats.max;
}

function renderFilter(rows) {
  const lines = ["FILTER count=" + rows.length];
  for (const record of rows) lines.push("ROW " + describe(record));
  return lines;
}

function renderLeaderboard(rows) {
  const lines = ["LEADERBOARD count=" + rows.length];
  let rank = 1;
  for (const record of rows) {
    lines.push("RANK=" + rank + " " + describe(record));
    rank += 1;
  }
  return lines;
}

module.exports = { summarize, reportLine, renderFilter, renderLeaderboard };
