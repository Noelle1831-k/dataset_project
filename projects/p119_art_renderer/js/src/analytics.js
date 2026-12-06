"use strict";

const { inkBps, layerHeader, scanLayer, sortedValues } = require("./query");
const { computeScore } = require("./ranking");

function medianOf(values) {
  const size = values.length;
  if (size === 0) {
    return 0;
  }
  const middle = Math.floor(size / 2);
  if (size % 2 === 1) {
    return values[middle];
  }
  return Math.floor((values[middle - 1] + values[middle]) / 2);
}

function varianceOf(values, mean) {
  const size = values.length;
  if (size === 0) {
    return 0;
  }
  let total = 0;
  for (const value of values) {
    const diff = value - mean;
    total += diff * diff;
  }
  return Math.floor(total / size);
}

function handleStats(store, args) {
  if (args.length !== 1) {
    return ["ERR ARGS"];
  }
  const layer = store.get(args[0]);
  if (layer === null) {
    return ["ERR ID"];
  }
  const metrics = scanLayer(layer);
  if (metrics.count === 0) {
    return ["ERR RANGE"];
  }
  const values = sortedValues(layer);
  const mean = Math.floor(metrics.total / metrics.count);
  const score = computeScore(layer, metrics);
  const parts = [
    "STATS " + layer.lid,
    "cnt " + metrics.count,
    "min " + metrics.low,
    "max " + metrics.high,
    "mean " + mean,
    "med " + medianOf(values),
    "var " + varianceOf(values, mean),
    "ink " + inkBps(metrics),
    "score " + score,
  ];
  return [layerHeader(layer), parts.join(" ")];
}

module.exports = {
  medianOf,
  varianceOf,
  handleStats,
};
