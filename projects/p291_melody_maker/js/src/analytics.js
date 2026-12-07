"use strict";

const ranking = require("./ranking");

function medianOf(values) {
  if (values.length === 0) {
    return 0;
  }
  const ordered = values.slice().sort((a, b) => a - b);
  const n = ordered.length;
  const mid = Math.floor(n / 2);
  if (n % 2 === 1) {
    return ordered[mid];
  }
  return Math.floor((ordered[mid - 1] + ordered[mid]) / 2);
}

function stats(store) {
  const events = store.events;
  let total = 0;
  let hits = 0;
  let lo = -1;
  let hi = -1;
  const pitches = [];
  const durs = [];
  for (let i = 0; i < events.length; i += 1) {
    const ev = events[i];
    total += ev.dur;
    durs.push(ev.dur);
    if (pitches.indexOf(ev.pitch) < 0) {
      pitches.push(ev.pitch);
    }
    if (lo < 0 || ev.pitch < lo) {
      lo = ev.pitch;
    }
    if (ev.pitch > hi) {
      hi = ev.pitch;
    }
    if (ranking.inScale(store, ev.pitch)) {
      hits += 1;
    }
  }
  const count = events.length;
  let mean = 0;
  if (count > 0) {
    mean = Math.floor(total / count);
  }
  const med = medianOf(durs);
  return (
    "STATS cnt=" + count + " total=" + total + " mean=" + mean + " med=" + med +
    " lo=" + lo + " hi=" + hi + " dist=" + pitches.length + " hits=" + hits
  );
}

module.exports = { stats, medianOf };
