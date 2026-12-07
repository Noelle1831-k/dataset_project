"use strict";

const { countActive, totalBeats } = require("./query");
const { medianOf } = require("./ranking");

function computeStats(store) {
  const tracks = store.allTracks();
  const count = tracks.length;
  const beats = totalBeats(tracks);
  const active = countActive(tracks);
  const values = [];
  for (const track of tracks) {
    values.push(track.beats);
  }
  const mean = count > 0 ? Math.floor(beats / count) : 0;
  const median = medianOf(values);
  const millis = store.tempo > 0 ? Math.floor(beats * 60000 / store.tempo) : 0;
  return { count, beats, mean, median, active, tempo: store.tempo, millis };
}

function buildStats(store) {
  const stats = computeStats(store);
  return `STATS ${stats.count} ${stats.beats} ${stats.mean} ${stats.median} ` +
    `${stats.active} ${stats.tempo} ${stats.millis}`;
}

function histogram(tracks) {
  const buckets = new Map();
  for (const track of tracks) {
    const key = track.bars;
    const current = buckets.has(key) ? buckets.get(key) : 0;
    buckets.set(key, current + 1);
  }
  const parts = [];
  const keys = Array.from(buckets.keys()).sort((a, b) => a - b);
  for (const key of keys) {
    parts.push(`${key}:${buckets.get(key)}`);
  }
  return parts.join(" | ");
}

module.exports = { computeStats, buildStats, histogram };
