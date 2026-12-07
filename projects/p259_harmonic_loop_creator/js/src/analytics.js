"use strict";

const parser = require("./parser");

function medianBeats(store) {
  if (store.count() === 0) {
    return 0;
  }
  const values = store.steps.map((step) => step.beats).sort((a, b) => a - b);
  const middle = Math.floor(values.length / 2);
  if (values.length % 2 === 1) {
    return values[middle];
  }
  return Math.floor((values[middle - 1] + values[middle]) / 2);
}

function dominantQuality(store) {
  const counts = {};
  for (const step of store.steps) {
    counts[step.quality] = (counts[step.quality] || 0) + 1;
  }
  let bestName = "none";
  let bestCount = 0;
  const names = Object.keys(counts).sort();
  for (const name of names) {
    if (counts[name] > bestCount) {
      bestName = name;
      bestCount = counts[name];
    }
  }
  return bestName;
}

function distinctRoots(store) {
  const seen = new Set();
  for (const step of store.steps) {
    seen.add(step.root);
  }
  return seen.size;
}

function stats(store, args) {
  if (args.length !== 0) {
    return ["ERR ARGS"];
  }
  const count = store.count();
  const beats = store.beatsTotal();
  let velocity = 0;
  for (const step of store.steps) {
    velocity += step.velocity;
  }
  const millis = Math.floor((beats * 60000) / store.bpm);
  const meanBeats = count > 0 ? Math.floor(beats / count) : 0;
  const meanVelocity = count > 0 ? Math.floor(velocity / count) : 0;
  const line = [
    "STATS count=" + count,
    "beats=" + beats,
    "ms=" + millis,
    "mean_beats=" + meanBeats,
    "median_beats=" + medianBeats(store),
    "mean_vel=" + meanVelocity,
    "roots=" + distinctRoots(store),
    "top_quality=" + dominantQuality(store),
    "shift=" + store.shift,
  ].join(" ");
  return [line];
}

module.exports = { medianBeats, dominantQuality, distinctRoots, stats };
