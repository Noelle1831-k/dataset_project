"use strict";

const storeMod = require("./store");

function bucketize(store, field) {
  const buckets = new Map();
  const items = storeMod.allItems(store);
  for (let i = 0; i < items.length; i += 1) {
    const item = items[i];
    const key = item[field];
    if (!buckets.has(key)) {
      buckets.set(key, [0, 0, 0]);
    }
    const values = buckets.get(key);
    const area = storeMod.clippedArea(store, item);
    values[0] += 1;
    values[1] += area;
    values[2] += area * item.opacity;
  }
  return buckets;
}

function medianSize(items) {
  if (items.length === 0) {
    return 0;
  }
  const values = items.map((item) => item.size).sort((a, b) => a - b);
  const mid = Math.floor(values.length / 2);
  if (values.length % 2 === 1) {
    return values[mid];
  }
  return Math.floor((values[mid - 1] + values[mid]) / 2);
}

function computeStats(store) {
  const items = storeMod.allItems(store);
  let count = 0;
  let totalArea = 0;
  let totalWeight = 0;
  let opacitySum = 0;
  for (let i = 0; i < items.length; i += 1) {
    const item = items[i];
    count += 1;
    const area = storeMod.clippedArea(store, item);
    totalArea += area;
    totalWeight += area * item.opacity;
    opacitySum += item.opacity;
  }
  const opacityAvg = count === 0 ? 0 : Math.floor(opacitySum / count);
  const layers = bucketize(store, "layer");
  const blends = bucketize(store, "blend");
  let bestLayer = null;
  let bestCount = 0;
  const layerKeys = Array.from(layers.keys()).sort((a, b) => a - b);
  for (let i = 0; i < layerKeys.length; i += 1) {
    const layer = layerKeys[i];
    const current = layers.get(layer)[0];
    if (current > bestCount) {
      bestLayer = layer;
      bestCount = current;
    }
  }
  const lines = [
    "count " + count,
    "area " + totalArea,
    "weight " + totalWeight,
    "opacity_avg " + opacityAvg,
    "size_median " + medianSize(items),
    "layers " + layers.size,
  ];
  for (let i = 0; i < layerKeys.length; i += 1) {
    const layer = layerKeys[i];
    const values = layers.get(layer);
    lines.push("layer " + layer + " " + values[0] + " " + values[1] + " " + values[2]);
  }
  const blendKeys = Array.from(blends.keys()).sort();
  lines.push("blends " + blends.size);
  for (let i = 0; i < blendKeys.length; i += 1) {
    const name = blendKeys[i];
    const values = blends.get(name);
    lines.push("blend " + name + " " + values[0] + " " + values[1] + " " + values[2]);
  }
  if (bestLayer === null) {
    lines.push("top_layer NONE 0");
  } else {
    lines.push("top_layer " + bestLayer + " " + bestCount);
  }
  return lines;
}

module.exports = { bucketize, medianSize, computeStats };
