"use strict";

const { computeStats } = require("./metrics");

function summarize(track) {
  const stats = computeStats(track);
  return { track, mean: stats.mean, peak: stats.peak, variance: stats.variance };
}

function filterTracks(registry, minimum, maximum, style) {
  const picked = [];
  for (const track of registry.allTracks()) {
    const summary = summarize(track);
    if (summary.mean < minimum * 100 || summary.mean > maximum * 100) continue;
    if (style !== undefined && track.style !== style) continue;
    picked.push(summary);
  }
  picked.sort((left, right) => {
    if (left.mean !== right.mean) return right.mean - left.mean;
    return left.track.trackId < right.track.trackId ? -1 : 1;
  });
  const lines = [`FILTER count=${picked.length}`];
  for (const item of picked) {
    const track = item.track;
    lines.push(
      `TRACK id=${track.trackId} mean_x100=${item.mean} style=${track.style} bars=${track.bars}`
    );
  }
  return lines.join("\n");
}

function leaderboard(registry, metric, limit) {
  const rows = [];
  for (const track of registry.allTracks()) {
    const summary = summarize(track);
    rows.push([summary[metric], track.trackId]);
  }
  rows.sort((left, right) => {
    if (left[0] !== right[0]) return right[0] - left[0];
    return left[1] < right[1] ? -1 : 1;
  });
  const visible = rows.slice(0, limit);
  const lines = [`LEADERBOARD metric=${metric} count=${visible.length}`];
  visible.forEach((row, index) => {
    lines.push(`RANK pos=${index + 1} id=${row[1]} value=${row[0]}`);
  });
  return lines.join("\n");
}

module.exports = { summarize, filterTracks, leaderboard };
