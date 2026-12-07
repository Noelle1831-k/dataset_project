"use strict";

// Integer statistical rollups and canonical report formatters.
function median(sortedValues) {
  const n = sortedValues.length;
  if (n === 0) return 0;
  if (n % 2 === 1) return sortedValues[Math.floor(n / 2)];
  const left = sortedValues[n / 2 - 1];
  const right = sortedValues[n / 2];
  return Math.floor((left + right) / 2);
}

function percentile90(sortedValues) {
  const n = sortedValues.length;
  if (n === 0) return 0;
  const rank = Math.floor((9 * n + 9) / 10);
  return sortedValues[rank - 1];
}

function summarize(frames) {
  const scores = frames.map((frame) => frame.score()).sort((a, b) => a - b);
  const n = scores.length;
  let totalScore = 0;
  let totalWidth = 0;
  let totalBorder = 0;
  for (const score of scores) totalScore += score;
  for (const frame of frames) {
    totalWidth += frame.width;
    totalBorder += frame.border;
  }
  const mean = n === 0 ? 0 : Math.floor(totalScore / n);
  const minimum = n === 0 ? 0 : scores[0];
  const maximum = n === 0 ? 0 : scores[n - 1];
  return `REPORT frames=${n} total_score=${totalScore} mean=${mean} median=${median(scores)} p90=${percentile90(scores)} min=${minimum} max=${maximum} total_width=${totalWidth} total_border=${totalBorder}`;
}

function detail(frame, revision) {
  return `REPORT ${frame.frameId} style=${frame.style} width=${frame.width} border=${frame.border} effect=${frame.effect} score=${frame.score()} rev=${revision}`;
}

module.exports = { summarize, detail, median, percentile90 };
