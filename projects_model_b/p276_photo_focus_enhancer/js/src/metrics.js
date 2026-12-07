"use strict";

const { clamp, divide, verdictOf } = require("./domain");

function evaluateMetrics(samples, base, intensity) {
  const count = samples.length;
  let total = 0;
  for (const value of samples) {
    total += value;
  }
  const mean = divide(total, count);
  const ordered = samples.slice().sort((left, right) => left - right);
  let median = ordered[count >> 1];
  if (count % 2 === 0) {
    median = divide(ordered[count / 2 - 1] + ordered[count / 2], 2);
  }
  const index = Math.floor(((count - 1) * 90) / 100);
  const p90 = ordered[index];
  const contrast = ordered[count - 1] - ordered[0];
  let energy = 0;
  for (let position = 1; position < count; position += 1) {
    energy += Math.abs(samples[position] - samples[position - 1]);
  }
  const averageGradient = count > 1 ? Math.floor(energy / (count - 1)) : 0;
  const score = clamp(base + divide(averageGradient * intensity, 100), 0, 1000);
  return { n: count, mean, median, p90, contrast, score, verdict: verdictOf(score) };
}

function renderMetrics(ident, stats) {
  return `OK METRICS id=${ident} mean=${stats.mean} median=${stats.median}`
    + ` p90=${stats.p90} contrast=${stats.contrast} score=${stats.score}`
    + ` verdict=${stats.verdict}`;
}

function renderRow(asset, stats) {
  return `ROW id=${asset.ident} score=${stats.score} mean=${stats.mean}`
    + ` contrast=${stats.contrast} verdict=${stats.verdict}`;
}

function renderAsset(asset, score, verdict, history) {
  return `ASSET id=${asset.ident} w=${asset.width} h=${asset.height}`
    + ` base=${asset.base} intensity=${asset.intensity}`
    + ` n=${asset.samples.length} score=${score} verdict=${verdict}`
    + ` history=${history}`;
}

module.exports = { evaluateMetrics, renderMetrics, renderRow, renderAsset };
