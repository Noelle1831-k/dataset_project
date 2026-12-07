"use strict";

const RATING_MAX = 10000;
const HOT_THRESHOLD = 8000;

function countingRatings(frames) {
  const buckets = new Map();
  for (const frame of frames) {
    const value = frame.rating;
    if (buckets.has(value)) {
      buckets.set(value, buckets.get(value) + 1);
    } else {
      buckets.set(value, 1);
    }
  }
  return buckets;
}

function totalOf(frames) {
  let total = 0;
  for (const frame of frames) {
    total += frame.rating;
  }
  return total;
}

function meanFloor(frames) {
  if (frames.length === 0) {
    return 0;
  }
  return Math.floor(totalOf(frames) / frames.length);
}

function medianFloor(frames) {
  if (frames.length === 0) {
    return 0;
  }
  const values = [];
  for (const frame of frames) {
    values.push(frame.rating);
  }
  values.sort((a, b) => a - b);
  const n = values.length;
  if (n % 2 === 1) {
    return values[Math.floor(n / 2)];
  }
  const low = values[n / 2 - 1];
  const high = values[n / 2];
  return Math.floor((low + high) / 2);
}

function outlierCount(frames, threshold) {
  let total = 0;
  for (const frame of frames) {
    if (frame.rating >= threshold) {
      total += 1;
    }
  }
  return total;
}

function stats(store) {
  const frames = store.allFrames();
  const mean = meanFloor(frames);
  const median = medianFloor(frames);
  const hot = outlierCount(frames, HOT_THRESHOLD);
  const parts = [
    "STATS",
    String(frames.length),
    String(store.catCount()),
    String(store.tagsTotal),
    String(store.applied),
    String(mean),
    String(median),
  ];
  const line = parts.join(" ");
  const detail = "HOT " + String(hot) + " MEAN " + String(mean) + " MEDIAN " + String(median);
  return { line, detail };
}

module.exports = { stats, meanFloor, medianFloor, totalOf, outlierCount, countingRatings, RATING_MAX };
