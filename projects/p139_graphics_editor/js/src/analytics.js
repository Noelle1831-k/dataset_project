"use strict";

function signedFloorMean(values) {
  const n = values.length;
  if (n === 0) {
    return 0;
  }
  let total = 0;
  for (let i = 0; i < n; i += 1) {
    total += values[i];
  }
  if (total < 0) {
    return -Math.floor(Math.abs(total) / n);
  }
  return Math.floor(total / n);
}

function signedFloorPair(a, b) {
  const total = a + b;
  if (total < 0) {
    return -Math.floor(Math.abs(total) / 2);
  }
  return Math.floor(total / 2);
}

function medianOf(values) {
  const n = values.length;
  if (n === 0) {
    return 0;
  }
  const ordered = values.slice();
  ordered.sort((a, b) => a - b);
  const mid = Math.floor(n / 2);
  if (n % 2 === 1) {
    return ordered[mid];
  }
  return signedFloorPair(ordered[mid - 1], ordered[mid]);
}

function summarize(store) {
  const layers = store.sortedAll();
  const n = layers.length;
  let totalW = 0;
  let totalH = 0;
  const pixels = [];
  const brights = [];
  const contrasts = [];
  for (let i = 0; i < layers.length; i += 1) {
    const layer = layers[i];
    totalW += layer.w;
    totalH += layer.h;
    pixels.push(layer.pixels);
    brights.push(layer.bright);
    contrasts.push(layer.contrast);
  }
  if (n === 0) {
    return [0, 0, 0, 0, 0, 0, 0, 0, 0];
  }
  let maxPixels = pixels[0];
  let minPixels = pixels[0];
  for (let i = 1; i < pixels.length; i += 1) {
    if (pixels[i] > maxPixels) {
      maxPixels = pixels[i];
    }
    if (pixels[i] < minPixels) {
      minPixels = pixels[i];
    }
  }
  const meanPixels = signedFloorMean(pixels);
  const medianPixels = medianOf(pixels);
  const meanBright = signedFloorMean(brights);
  const meanContrast = signedFloorMean(contrasts);
  return [n, totalW, totalH, meanPixels, medianPixels, maxPixels, minPixels, meanBright, meanContrast];
}

function statsRow(store) {
  const values = summarize(store);
  const parts = ["STATS"];
  for (let i = 0; i < values.length; i += 1) {
    parts.push(String(values[i]));
  }
  return parts.join(" ");
}

function bandCounts(store) {
  let low = 0;
  let mid = 0;
  let high = 0;
  const items = store.all();
  for (let i = 0; i < items.length; i += 1) {
    const pixels = items[i].pixels;
    if (pixels < 1000) {
      low += 1;
    } else if (pixels < 100000) {
      mid += 1;
    } else {
      high += 1;
    }
  }
  return [low, mid, high];
}

function spreadReport(store) {
  const stats = summarize(store);
  if (stats[0] === 0) {
    return "STATS empty";
  }
  const span = stats[5] - stats[6];
  return "STATS span " + String(span) + " bands " + String(bandCounts(store));
}

module.exports = {
  signedFloorMean,
  signedFloorPair,
  medianOf,
  summarize,
  statsRow,
  bandCounts,
  spreadReport,
};
