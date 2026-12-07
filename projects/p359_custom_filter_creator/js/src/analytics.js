"use strict";

const CHECKSUM_MOD = 1000000007;

function clampPixel(value) {
  if (value < 0) {
    return 0;
  }
  if (value > 255) {
    return 255;
  }
  return value;
}

function truncDiv(value, denom) {
  if (denom <= 0) {
    return 0;
  }
  if (value >= 0) {
    return Math.floor(value / denom);
  }
  return -Math.floor(-value / denom);
}

function gridChecksum(grid) {
  let digest = 0;
  for (let index = 0; index < grid.length; index += 1) {
    digest = (digest * 131 + grid[index]) % CHECKSUM_MOD;
  }
  return digest;
}

function gridSum(grid) {
  let total = 0;
  for (let index = 0; index < grid.length; index += 1) {
    total += grid[index];
  }
  return total;
}

function gridMetrics(grid) {
  const count = grid.length;
  let total = 0;
  let low = 255;
  let high = 0;
  for (let index = 0; index < count; index += 1) {
    const value = grid[index];
    total += value;
    if (value < low) {
      low = value;
    }
    if (value > high) {
      high = value;
    }
  }
  if (count === 0) {
    return { checksum: 0, mean: 0, min: 0, max: 0, median: 0 };
  }
  const ordered = grid.slice().sort((left, right) => left - right);
  const median = ordered[Math.floor((count - 1) / 2)];
  return {
    checksum: gridChecksum(grid),
    mean: Math.floor(total / count),
    min: low,
    max: high,
    median: median,
  };
}

function sumOfMeans(state) {
  let total = 0;
  const keys = Object.keys(state.images);
  for (let index = 0; index < keys.length; index += 1) {
    total += gridMetrics(state.images[keys[index]].grid).mean;
  }
  return total;
}

module.exports = { clampPixel, truncDiv, gridChecksum, gridSum, gridMetrics, sumOfMeans };
