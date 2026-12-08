"use strict";

const { pixelChecksum } = require("./domain");

function computeStats(image) {
  const ordered = image.px.slice().sort((a, b) => a - b);
  const n = ordered.length;
  let sum = 0;
  for (const value of ordered) sum += value;
  const p90Index = Math.floor((90 * n + 99) / 100) - 1;
  return {
    n,
    min: ordered[0],
    max: ordered[n - 1],
    mean: Math.floor(sum / n),
    median: ordered[Math.floor((n - 1) / 2)],
    p90: ordered[Math.max(0, Math.min(n - 1, p90Index))],
    checksum: pixelChecksum(image),
  };
}

function histogram(image) {
  const counts = [0, 0, 0, 0, 0, 0, 0, 0];
  for (const value of image.px) counts[Math.min(7, Math.floor(value / 32))] += 1;
  return counts;
}

function metricValue(image, name) {
  const ordered = image.px.slice().sort((a, b) => a - b);
  if (name === "min") return ordered[0];
  if (name === "max") return ordered[ordered.length - 1];
  if (name === "mean") {
    let sum = 0;
    for (const value of ordered) sum += value;
    return Math.floor(sum / ordered.length);
  }
  if (name === "checksum") return pixelChecksum(image);
  return null;
}

function formatInspect(image) {
  const stats = computeStats(image);
  const bins = histogram(image).join(",");
  return `OK INSPECT ${image.id} ${image.w} ${image.h} ${stats.n} ${stats.min} ` +
    `${stats.max} ${stats.mean} ${stats.median} ${stats.p90} ${stats.checksum} ${bins}`;
}

module.exports = { computeStats, histogram, metricValue, formatInspect };
