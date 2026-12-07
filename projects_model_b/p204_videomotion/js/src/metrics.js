"use strict";

const { sortedFrames } = require("./search");

function medianOf(values) {
  const count = values.length;
  if (count === 0) {
    return 0;
  }
  if (count % 2 === 1) {
    return values[Math.floor(count / 2)];
  }
  return Math.floor((values[count / 2 - 1] + values[count / 2]) / 2);
}

function percentileOf(values, percent) {
  const count = values.length;
  if (count === 0) {
    return 0;
  }
  const index = Math.floor(((count - 1) * percent) / 100);
  return values[index];
}

function peakSample(clip) {
  let peak = -1;
  let peakBps = 0;
  for (const frame of sortedFrames(clip)) {
    const bps = clip.marks.get(frame);
    if (peak < 0 || bps > peakBps) {
      peak = frame;
      peakBps = bps;
    }
  }
  return { peak, peakBps };
}

function evaluateReport(clip) {
  const values = Array.from(clip.marks.values()).sort((left, right) => left - right);
  const count = values.length;
  let total = 0;
  for (const value of values) {
    total += value;
  }
  const mean = count > 0 ? Math.floor(total / count) : 0;
  const { peak, peakBps } = peakSample(clip);
  const coverage = Math.floor((count * 10000) / clip.frames);
  return {
    marks: count,
    sum: total,
    mean,
    median: medianOf(values),
    p90: percentileOf(values, 90),
    peak,
    peakBps,
    coverage,
  };
}

function renderReport(clip) {
  const stats = evaluateReport(clip);
  return [
    `OK REPORT ${clip.clipId} marks=${stats.marks} sum=${stats.sum} mean=${stats.mean}` +
      ` median=${stats.median} p90=${stats.p90} peak=${stats.peak}` +
      ` peak_bps=${stats.peakBps} coverage=${stats.coverage}`,
  ];
}

function renderFrameLines(clipId, rows) {
  const lines = [`OK FILTER ${clipId} count=${rows.length}`];
  for (const [frame, bps] of rows) {
    lines.push(`FRAME ${frame} ${bps}`);
  }
  return lines;
}

module.exports = { medianOf, percentileOf, peakSample, evaluateReport, renderReport, renderFrameLines };
