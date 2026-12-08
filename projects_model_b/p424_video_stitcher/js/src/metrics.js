"use strict";

function renderClip(clip) {
  return `CLIP id=${clip.id} duration=${clip.duration} fps=${clip.fps} ` +
    `res=${clip.width}x${clip.height} bitrate=${clip.bitrate} quality=${clip.quality}`;
}

function renderProject(project) {
  return `PROJECT id=${project.id} clips=${project.clipIds.join(",")} mode=${project.mode} ` +
    `total=${project.total} smooth=${project.smooth} overlap=${project.requested} ` +
    `clamped=${project.clamped} alerts=${project.alerts}`;
}

function renderRank(rank, pid, value) {
  return `RANK rank=${rank} project=${pid} value=${value}`;
}

function summarize(values) {
  const ordered = [...values].sort((a, b) => a - b);
  const count = ordered.length;
  if (count === 0) return { count: 0, mean: 0, median: 0, p90: 0, outliers: 0 };
  const mean = Math.floor(ordered.reduce((sum, value) => sum + value, 0) / count);
  const median = count % 2 ? ordered[Math.floor(count / 2)] :
    Math.floor((ordered[count / 2 - 1] + ordered[count / 2]) / 2);
  const p90 = ordered[Math.floor(((count - 1) * 90) / 100)];
  const mad = Math.floor(ordered.reduce(
    (sum, value) => sum + Math.abs(value - mean), 0) / count);
  const outliers = mad === 0 ? 0 : ordered.filter(
    (value) => Math.abs(value - mean) > 2 * mad).length;
  return { count, mean, median, p90, outliers };
}

function renderStats(scope, metric, report) {
  return `OK QUERY mode=stats scope=${scope} metric=${metric} count=${report.count} ` +
    `mean=${report.mean} median=${report.median} p90=${report.p90} outliers=${report.outliers}`;
}

module.exports = { renderClip, renderProject, renderRank, summarize, renderStats };
