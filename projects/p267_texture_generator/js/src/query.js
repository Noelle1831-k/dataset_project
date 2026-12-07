"use strict";

const { checksum, totals, distinctCount } = require("./store");

const BUCKETS = 8;

function layerStats(layer) {
  const { low, high, total } = totals(layer);
  const count = layer.pixels.length;
  const ordered = layer.pixels.slice().sort((a, b) => a - b);
  const median = ordered[Math.floor((count - 1) / 2)];
  const mean = Math.floor(total / count);
  return [low, high, total, mean, median, distinctCount(layer), checksum(layer)];
}

function layerHistogram(layer) {
  const counts = new Array(BUCKETS).fill(0);
  for (const value of layer.pixels) {
    let index = Math.floor(value * BUCKETS / 256);
    if (index >= BUCKETS) {
      index = BUCKETS - 1;
    }
    counts[index] += 1;
  }
  return counts;
}

function statsLine(layer) {
  return "OK STATS " + [layer.id].concat(layerStats(layer)).join(" ");
}

function histLine(layer) {
  return "OK HIST " + [layer.id].concat(layerHistogram(layer)).join(" ");
}

module.exports = { BUCKETS, layerStats, layerHistogram, statsLine, histLine };
