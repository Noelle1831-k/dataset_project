"use strict";

const { collectRange, filteredClips } = require("./query");
const { bestClip } = require("./ranking");

function durationMedian(store) {
  if (store.clips.length === 0) {
    return 0;
  }
  const values = store.clips.map((clip) => clip.duration).sort((a, b) => a - b);
  const middle = Math.floor(values.length / 2);
  if (values.length % 2 === 1) {
    return values[middle];
  }
  return Math.floor((values[middle - 1] + values[middle]) / 2);
}

function renderStats(store) {
  const count = store.clips.length;
  const total = store.clips.reduce((sum, clip) => sum + clip.duration, 0);
  const average = count === 0 ? 0 : Math.floor(total / count);
  const median = durationMedian(store);
  const overlays = store.clips.reduce((sum, clip) => sum + clip.overlays, 0);
  const audioSum = store.clips.reduce((sum, clip) => sum + clip.gain, 0);
  const filtered = filteredClips(store).length;
  const best = bestClip(store);
  const bestId = best === null ? "-" : best.cid;
  console.log(`STATS ${count} ${total} ${average} ${median} ${overlays} ` +
    `${audioSum} ${filtered} ${bestId}`);
}

function renderExport(store, low, high) {
  const selected = collectRange(store, low, high);
  let sourceDuration = 0;
  let cost = 0;
  for (const clip of selected) {
    sourceDuration += clip.duration;
    cost += clip.duration;
    cost += Math.floor((clip.duration * clip.intensity) / 20000);
    cost += clip.overlays * 500;
    cost += (clip.gain >= 0 ? clip.gain : -clip.gain) * 2;
  }
  console.log(`EXPORT ${selected.length} ${sourceDuration} ${cost}`);
  return cost;
}

module.exports = { durationMedian, renderStats, renderExport };
