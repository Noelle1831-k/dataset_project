"use strict";

const { LONG_CLIP_MS, clipLength } = require("./domain");

function percentileValue(values, percentile) {
  if (values.length === 0) return 0;
  const index = Math.floor(((values.length - 1) * percentile) / 100);
  return values[index];
}

function summarize(clips) {
  const count = clips.length;
  if (count === 0) {
    return {
      count: 0, totalLen: 0, meanLen: 0, medianLen: 0, p90Len: 0,
      minLen: 0, maxLen: 0, avgScore: 0, longCount: 0,
    };
  }
  const lengths = clips.map((clip) => clipLength(clip)).sort((a, b) => a - b);
  const totalLen = lengths.reduce((total, value) => total + value, 0);
  const meanLen = Math.floor(totalLen / count);
  let medianLen;
  if (count % 2 === 1) {
    medianLen = lengths[Math.floor(count / 2)];
  } else {
    medianLen = Math.floor(
      (lengths[count / 2 - 1] + lengths[count / 2]) / 2
    );
  }
  const totalScore = clips.reduce((total, clip) => total + clip.scoreBp, 0);
  const longCount = clips.filter((clip) => clipLength(clip) > LONG_CLIP_MS).length;
  return {
    count,
    totalLen,
    meanLen,
    medianLen,
    p90Len: percentileValue(lengths, 90),
    minLen: lengths[0],
    maxLen: lengths[lengths.length - 1],
    avgScore: Math.floor(totalScore / count),
    longCount,
  };
}

function renderReport(clips) {
  const stats = summarize(clips);
  return [
    `OK REPORT count=${stats.count} total_len=${stats.totalLen} ` +
    `mean_len=${stats.meanLen} median_len=${stats.medianLen} ` +
    `p90_len=${stats.p90Len} min_len=${stats.minLen} ` +
    `max_len=${stats.maxLen} avg_score=${stats.avgScore} ` +
    `long_clips=${stats.longCount}`,
  ];
}

function renderClip(clip) {
  return (
    `CLIP id=${clip.id} source=${clip.source} start=${clip.startMs} ` +
    `end=${clip.endMs} len=${clipLength(clip)} ` +
    `priority=${clip.priority} score=${clip.scoreBp}`
  );
}

function renderFilter(total, rows) {
  const lines = [`OK FILTER total=${total} shown=${rows.length}`];
  for (const clip of rows) lines.push(renderClip(clip));
  return lines;
}

function renderInspect(clip, revision) {
  return [
    `OK INSPECT id=${clip.id} source=${clip.source} start=${clip.startMs} ` +
    `end=${clip.endMs} len=${clipLength(clip)} ` +
    `priority=${clip.priority} score=${clip.scoreBp} rev=${revision}`,
  ];
}

module.exports = {
  percentileValue,
  summarize,
  renderReport,
  renderClip,
  renderFilter,
  renderInspect,
};
