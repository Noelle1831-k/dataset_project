"use strict";

const { activeArtists, genreCount } = require("./registry");

const ok = (lines) => ({ ok: true, lines, stop: false });

function resolveMean(values) {
  if (!values.length) return 0;
  return Math.floor(values.reduce((total, value) => total + value, 0) / values.length);
}

function resolveMedian(values) {
  if (!values.length) return 0;
  const ordered = values.slice().sort((left, right) => left - right);
  const middle = Math.floor(ordered.length / 2);
  if (ordered.length % 2 === 1) {
    return ordered[middle];
  }
  return Math.floor((ordered[middle - 1] + ordered[middle]) / 2);
}

function resolvePercentile90(values) {
  if (!values.length) return 0;
  const ordered = values.slice().sort((left, right) => left - right);
  const rank = Math.floor((9 * ordered.length + 9) / 10);
  return ordered[rank - 1];
}

function evaluateSummary(registry) {
  const active = activeArtists(registry);
  const fees = active.map((artist) => artist.fee);
  const draws = active.map((artist) => artist.draw);
  const drawMedian = resolveMedian(draws);
  const outliers = draws.filter((draw) => draw > 2 * drawMedian).length;
  const profit = registry.totalRevenue - registry.totalCost;
  const lines = [
    `SUMMARY day=${registry.day} lineup=${registry.artists.length} active=${active.length} `
      + `capacity=${registry.capacity} budget=${registry.budget} revenue=${registry.totalRevenue} `
      + `cost=${registry.totalCost} profit=${profit} attendance=${registry.lastAttendance} `
      + `satisfaction=${registry.lastSatisfaction} genres=${genreCount(registry)}`,
    `STATS fee_mean=${resolveMean(fees)} fee_median=${resolveMedian(fees)} `
      + `draw_mean=${resolveMean(draws)} draw_median=${drawMedian} `
      + `draw_p90=${resolvePercentile90(draws)} draw_outliers=${outliers}`,
  ];
  return ok(lines);
}

module.exports = { evaluateSummary, resolveMean, resolveMedian, resolvePercentile90 };
