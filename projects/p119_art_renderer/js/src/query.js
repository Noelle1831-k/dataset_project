"use strict";

const INK_LEVEL = 127;

function scanLayer(layer) {
  const pixels = layer.pixels;
  const count = pixels.length;
  if (count === 0) {
    return { count: 0, low: 0, high: 0, total: 0, ink: 0 };
  }
  let low = pixels[0];
  let high = pixels[0];
  let total = 0;
  let ink = 0;
  let index = 0;
  while (index < count) {
    const value = pixels[index];
    if (value < low) {
      low = value;
    } else if (value > high) {
      high = value;
    }
    total += value;
    if (value > INK_LEVEL) {
      ink += 1;
    }
    index += 1;
  }
  return { count, low, high, total, ink };
}

function sortedValues(layer) {
  const values = layer.pixels.slice();
  values.sort((a, b) => a - b);
  return values;
}

function inkBps(metrics) {
  if (metrics.count === 0) {
    return 0;
  }
  return Math.floor((metrics.ink * 10000) / metrics.count);
}

function layerHeader(layer) {
  return "LAYER " + layer.lid + " " + layer.w + " " + layer.h + " " + layer.palette;
}

function compareId(a, b) {
  if (a < b) {
    return -1;
  }
  if (a > b) {
    return 1;
  }
  return 0;
}

function collectLayers(store, keepAll) {
  const entries = [];
  for (const lid of store.layers.keys()) {
    const layer = store.layers.get(lid);
    if (keepAll || layer.edits > 0) {
      entries.push(layer);
    }
  }
  entries.sort((a, b) => compareId(a.lid, b.lid));
  return entries;
}

module.exports = {
  INK_LEVEL,
  scanLayer,
  sortedValues,
  inkBps,
  layerHeader,
  compareId,
  collectLayers,
};
