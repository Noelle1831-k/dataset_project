"use strict";

const { truncDiv } = require("./parser");

const BUCKET_SHIFT = 5;
const BUCKET_SPAN = 8;

function bucketKey(color) {
  let r = color[0] >> BUCKET_SHIFT;
  let g = color[1] >> BUCKET_SHIFT;
  let b = color[2] >> BUCKET_SHIFT;
  if (r > 7) {
    r = 7;
  }
  if (g > 7) {
    g = 7;
  }
  if (b > 7) {
    b = 7;
  }
  return r * BUCKET_SPAN * BUCKET_SPAN + g * BUCKET_SPAN + b;
}

function accumulate(colors) {
  const buckets = new Map();
  for (const color of colors) {
    const key = bucketKey(color);
    let cell = buckets.get(key);
    if (cell === undefined) {
      cell = [0, 0, 0, 0];
      buckets.set(key, cell);
    }
    cell[0] += 1;
    cell[1] += color[0];
    cell[2] += color[1];
    cell[3] += color[2];
  }
  return buckets;
}

function compareRows(left, right) {
  if (left[0] !== right[0]) {
    return right[0] - left[0];
  }
  return left[1] - right[1];
}

function rankBuckets(buckets, limit) {
  const merged = [];
  for (const [key, cell] of buckets) {
    const count = cell[0];
    if (count <= 0) {
      continue;
    }
    merged.push([
      count,
      key,
      truncDiv(cell[1], count),
      truncDiv(cell[2], count),
      truncDiv(cell[3], count),
    ]);
  }
  merged.sort(compareRows);
  const ranked = [];
  for (let i = 0; i < merged.length; i += 1) {
    if (i >= limit) {
      break;
    }
    const row = merged[i];
    ranked.push([row[2], row[3], row[4], row[0]]);
  }
  return ranked;
}

function buildPalette(colors, limit) {
  if (limit <= 0) {
    return [];
  }
  return rankBuckets(accumulate(colors), limit);
}

module.exports = { bucketKey, accumulate, rankBuckets, buildPalette };
