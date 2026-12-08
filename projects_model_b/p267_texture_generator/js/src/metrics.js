'use strict';

/** Integer value-noise rendering, statistical rollups and output formatters. */

const { textureKey } = require('./domain');

const GRID = 32;
const MOD = 2147483647;
const BINS = 8;

function noiseHash(a, b, c) {
  let x = (a * 1103515245 + b * 12345 + c * 7919) % MOD;
  x = (x * 48271 + 12345) % MOD;
  x = (x * 16807 + 7) % MOD;
  return x;
}

function rawSample(tex, index) {
  const base = noiseHash(tex.seed, index, tex.scale);
  const grain = noiseHash(tex.seed + 31, index, tex.octaves);
  let value = base % 256;
  value += Math.floor(((grain % 128) * tex.octaves) / 8);
  let delta = value - 128;
  if (delta >= 0) {
    delta = Math.floor((delta * tex.contrast) / 100);
  } else {
    delta = -Math.floor((-delta * tex.contrast) / 100);
  }
  value = 128 + delta;
  if (value < 0) {
    return 0;
  }
  if (value > 255) {
    return 255;
  }
  return value;
}

function renderPixels(tex) {
  const raw = [];
  for (let i = 0; i < GRID; i += 1) {
    raw.push(rawSample(tex, i));
  }
  if (tex.tiling !== 'SEAMLESS') {
    return raw;
  }
  const out = [];
  for (let i = 0; i < GRID; i += 1) {
    out.push(Math.floor((raw[i] + raw[(i + 1) % GRID]) / 2));
  }
  return out;
}

function evaluateMetrics(pixels) {
  const ordered = pixels.slice().sort((a, b) => a - b);
  let total = 0;
  let energy = 0;
  let covered = 0;
  let checksum = 0;
  for (let i = 0; i < GRID; i += 1) {
    total += pixels[i];
    energy += pixels[i] * pixels[i];
    if (pixels[i] >= 128) {
      covered += 1;
    }
    checksum += pixels[i] * (i + 1);
  }
  return {
    mean: Math.floor(total / GRID),
    median: ordered[15],
    min: ordered[0],
    max: ordered[GRID - 1],
    spread: ordered[GRID - 1] - ordered[0],
    energy: Math.floor(energy / GRID),
    coverage_bp: Math.floor(covered * 10000 / GRID),
    unique: new Set(pixels).size,
    checksum: checksum % 1000000,
  };
}

function histogram(pixels) {
  const counts = [0, 0, 0, 0, 0, 0, 0, 0];
  for (const value of pixels) {
    counts[Math.floor((value * BINS) / 256)] += 1;
  }
  return counts.map((count) => Math.floor(count * 10000 / GRID));
}

function formatReport(tex) {
  const pixels = renderPixels(tex);
  const met = evaluateMetrics(pixels);
  const bins = histogram(pixels);
  const lines = ['REPORT id=' + tex.tid + ' blend=' + tex.blend + ' tiling=' + tex.tiling];
  lines.push('METRICS mean=' + met.mean + ' median=' + met.median + ' min=' + met.min
    + ' max=' + met.max + ' spread=' + met.spread + ' energy=' + met.energy
    + ' coverage_bp=' + met.coverage_bp + ' unique=' + met.unique
    + ' checksum=' + met.checksum);
  const parts = [];
  for (let i = 0; i < BINS; i += 1) {
    parts.push('b' + i + '=' + bins[i]);
  }
  lines.push('HISTOGRAM ' + parts.join(' '));
  return lines;
}

function formatReportAll(registry) {
  const count = registry.count();
  let seam = 0;
  let checksum = 0;
  for (const tex of registry.values()) {
    if (tex.tiling === 'SEAMLESS') {
      seam += 1;
    }
    checksum += evaluateMetrics(renderPixels(tex)).checksum;
  }
  return [
    'REPORT ALL count=' + count,
    'STATS avg_contrast=' + Math.floor(registry.totalOf('contrast') / count)
      + ' avg_scale=' + Math.floor(registry.totalOf('scale') / count)
      + ' avg_octaves=' + Math.floor(registry.totalOf('octaves') / count)
      + ' seam_bp=' + Math.floor(seam * 10000 / count)
      + ' checksum=' + (checksum % 1000000),
  ];
}

function formatFilter(items) {
  const lines = ['FILTER count=' + items.length];
  for (const tex of items) {
    lines.push('ITEM ' + textureKey(tex));
  }
  return lines;
}

function formatLeaderboard(key, items) {
  const lines = ['LEADERBOARD key=' + key + ' top=' + items.length];
  for (let i = 0; i < items.length; i += 1) {
    lines.push('RANK pos=' + (i + 1) + ' id=' + items[i].tid + ' value=' + items[i][key]);
  }
  return lines;
}

module.exports = {
  BINS,
  GRID,
  evaluateMetrics,
  formatFilter,
  formatLeaderboard,
  formatReport,
  formatReportAll,
  histogram,
  noiseHash,
  rawSample,
  renderPixels,
};
