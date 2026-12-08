"use strict";

function median(values) {
  if (values.length === 0) return 0;
  const ordered = values.slice().sort((left, right) => left - right);
  const middle = Math.floor(ordered.length / 2);
  if (ordered.length % 2 === 1) return ordered[middle];
  return Math.floor((ordered[middle - 1] + ordered[middle]) / 2);
}

function percentileNearest(values, percent) {
  if (values.length === 0) return 0;
  const ordered = values.slice().sort((left, right) => left - right);
  let index = Math.floor((percent * ordered.length + 99) / 100) - 1;
  index = Math.max(0, Math.min(index, ordered.length - 1));
  return ordered[index];
}

function buildSummary(repo, config) {
  const patterns = repo.all();
  const aggregate = repo.aggregate();
  let densityTotal = 0;
  const hitCounts = [];
  for (const pattern of patterns) {
    densityTotal += pattern.density();
    hitCounts.push(pattern.hits());
  }
  const meanDensity = patterns.length === 0 ? 0 : Math.floor(densityTotal / patterns.length);
  return `SUMMARY patterns=${aggregate.patterns} hits=${aggregate.hits} mean_density=${meanDensity} median_hits=${median(hitCounts)} p90_hits=${percentileNearest(hitCounts, 90)} mutations=${aggregate.mutations} placements=${aggregate.placements} bpm=${config.bpm} swing=${config.swing} quantize=${config.quantize}`;
}

function metricScore(pattern, metric, config) {
  if (metric === "hits") return pattern.hits();
  if (metric === "density") return pattern.density();
  if (metric === "velocity") return pattern.avgVelocity();
  return pattern.energy(config);
}

function renderLeaderboard(patterns, metric, config) {
  if (patterns.length === 0) return ["NONE"];
  const lines = [];
  patterns.forEach((pattern, index) => {
    lines.push(`RANK ${index + 1} id=${pattern.ident} metric=${metric} score=${metricScore(pattern, metric, config)}`);
  });
  return lines;
}

function renderInspection(pattern) {
  return pattern.inspect();
}

module.exports = { median, percentileNearest, buildSummary, renderLeaderboard, renderInspection };
