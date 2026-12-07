"use strict";

// Predicate scans: identifier listings, filter selectors and luma histograms.

const analytics = require("./analytics");

const BUCKETS = 8;
const BUCKET_WIDTH = 32;

function selectedIds(store, filterName) {
  const ids = store.ids();
  if (filterName === null) {
    return ids;
  }
  const picked = [];
  for (let idx = 0; idx < ids.length; idx += 1) {
    const image = store.get(ids[idx]);
    if (image.lastFilter === filterName) {
      picked.push(ids[idx]);
    }
  }
  return picked;
}

function histogram(image, bucket) {
  let count = 0;
  for (let idx = 0; idx < image.count; idx += 1) {
    const base = idx * 3;
    const tone = analytics.luma(image.pixels[base], image.pixels[base + 1], image.pixels[base + 2]);
    if (Math.floor(tone / BUCKET_WIDTH) === bucket) {
      count += 1;
    }
  }
  return count;
}

module.exports = { BUCKETS: BUCKETS, BUCKET_WIDTH: BUCKET_WIDTH, selectedIds: selectedIds, histogram: histogram };
