"use strict";

function sortedFrames(clip) {
  return Array.from(clip.marks.keys()).sort((left, right) => left - right);
}

function scanWindow(clip, start, end) {
  const samples = [];
  for (const frame of sortedFrames(clip)) {
    if (frame < start) {
      continue;
    }
    if (frame > end) {
      break;
    }
    samples.push([frame, clip.marks.get(frame)]);
  }
  return samples;
}

function filterFrames(clip, minBps, start, end) {
  return scanWindow(clip, start, end).filter((sample) => sample[1] >= minBps);
}

function compareRank(left, right) {
  if (left[1] !== right[1]) {
    return right[1] - left[1];
  }
  return left[0] - right[0];
}

function leaderboardRows(clip, k) {
  return scanWindow(clip, 0, clip.frames - 1)
    .sort(compareRank)
    .slice(0, k);
}

function trackWindow(clip, start, end) {
  const samples = scanWindow(clip, start, end);
  const count = samples.length;
  let total = 0;
  let peak = -1;
  let peakBps = 0;
  for (const [frame, bps] of samples) {
    total += bps;
    if (peak < 0 || bps > peakBps) {
      peak = frame;
      peakBps = bps;
    }
  }
  const mean = count > 0 ? Math.floor(total / count) : 0;
  const span = count >= 2 ? samples[count - 1][0] - samples[0][0] : 0;
  return { count, mean, peak, peakBps, span };
}

function renderRankLines(clip, k) {
  const rows = leaderboardRows(clip, k);
  const lines = [`OK LEADERBOARD ${clip.clipId} count=${rows.length}`];
  rows.forEach((row, index) => {
    lines.push(`RANK ${index + 1} frame=${row[0]} bps=${row[1]}`);
  });
  return { ok: true, lines };
}

module.exports = {
  sortedFrames,
  scanWindow,
  filterFrames,
  leaderboardRows,
  trackWindow,
  renderRankLines,
};
