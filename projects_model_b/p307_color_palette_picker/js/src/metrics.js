"use strict";

function evaluateMetrics(colors) {
  const count = colors.length;
  if (count === 0) {
    return { count: 0, total: 0, mean: 0, median: 0, dominant: -1 };
  }
  let total = 0;
  let luminanceSum = 0;
  const histogram = new Array(16).fill(0);
  for (const color of colors) {
    total += color.weight;
    luminanceSum += color.lum;
    histogram[color.bucket] += color.weight;
  }
  const luminances = colors.map((color) => color.lum).sort((a, b) => a - b);
  const mean = Math.floor(luminanceSum / count);
  const median = luminances[Math.floor((count - 1) / 2)];
  let dominant = 0;
  let best = -1;
  for (let bucket = 0; bucket < 16; bucket += 1) {
    if (histogram[bucket] > best) {
      best = histogram[bucket];
      dominant = bucket;
    }
  }
  return {
    count,
    total,
    mean,
    median,
    dominant,
  };
}

function renderPalette(projectId, colors) {
  const body = colors.length
    ? colors.map((color) => `${color.hex}:${color.weight}:${color.complement}`).join(",")
    : "-";
  return `PALETTE ${projectId} ${colors.length} ${body}`;
}

function renderMetrics(summary) {
  return `METRICS ${summary.count} ${summary.total} ${summary.mean} ${summary.median} ${summary.dominant}`;
}

module.exports = { evaluateMetrics, renderPalette, renderMetrics };
