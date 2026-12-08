"use strict";
// Integer statistical rollups and canonical text renderers.

function computeSummary(videos) {
  const coverages = videos.map((video) => {
    let covered = 0;
    for (const cue of video.cues) covered += cue.durMs;
    return Math.floor((covered * 10000) / video.durMs);
  });
  let total = 0;
  for (const value of coverages) total += value;
  const mean = coverages.length === 0 ? 0 : Math.floor(total / coverages.length);
  let median = 0;
  if (coverages.length > 0) {
    const ordered = coverages.slice().sort((a, b) => a - b);
    const middle = Math.floor(ordered.length / 2);
    median = ordered.length % 2 === 1
      ? ordered[middle]
      : Math.floor((ordered[middle - 1] + ordered[middle]) / 2);
  }
  return { count: coverages.length, meanCovBp: mean, medianCovBp: median };
}

function evaluateMetrics(videos) {
  return computeSummary(videos);
}

function percentile(values, percent) {
  if (values.length === 0) return 0;
  const ordered = values.slice().sort((a, b) => a - b);
  let rank = Math.floor((percent * ordered.length + 99) / 100);
  if (rank < 1) rank = 1;
  if (rank > ordered.length) rank = ordered.length;
  return ordered[rank - 1];
}

function coverageOf(video) {
  let covered = 0;
  for (const cue of video.cues) covered += cue.durMs;
  return Math.floor((covered * 10000) / video.durMs);
}

function charCount(video) {
  let total = 0;
  for (const cue of video.cues) total += cue.text.length;
  return total;
}

function gapCount(video) {
  if (video.cues.length === 0) return 0;
  let count = 0;
  let cursor = 0;
  for (const cue of video.cues) {
    if (cue.startMs > cursor) count += 1;
    cursor = cue.startMs + cue.durMs;
  }
  if (cursor < video.durMs) count += 1;
  return count;
}

function formatReport(video) {
  const stats = evaluateMetrics([video]);
  return `REPORT vid=${video.vid} dur_ms=${video.durMs} cues=${video.cues.length} ` +
    `cov_bp=${stats.meanCovBp} chars=${charCount(video)} gaps=${gapCount(video)}`;
}

function formatLeaderboard(selected) {
  if (selected.length === 0) return ["LEADERBOARD empty"];
  const lines = selected.map((video, index) =>
    `RANK ${index + 1} vid=${video.vid} cues=${video.cues.length} ` +
    `cov_bp=${coverageOf(video)} chars=${charCount(video)}`);
  const stats = evaluateMetrics(selected);
  lines.push(`END count=${stats.count} mean_cov_bp=${stats.meanCovBp}`);
  return lines;
}

function errorLine(code) {
  return "ERR " + code;
}

module.exports = { evaluateMetrics, percentile, formatReport, formatLeaderboard, errorLine };
