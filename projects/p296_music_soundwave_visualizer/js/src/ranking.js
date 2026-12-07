"use strict";

const { isqrt } = require("./parser");

function trackEnergy(track) {
  let energy = 0;
  for (const value of track.samples) {
    energy += value * value;
  }
  return energy;
}

function trackPeak(track) {
  let peak = 0;
  for (const value of track.samples) {
    const magnitude = value >= 0 ? value : -value;
    if (magnitude > peak) {
      peak = magnitude;
    }
  }
  return peak;
}

function compareTracks(left, right) {
  const leftEnergy = trackEnergy(left);
  const rightEnergy = trackEnergy(right);
  if (leftEnergy !== rightEnergy) {
    return rightEnergy - leftEnergy;
  }
  const leftPeak = trackPeak(left);
  const rightPeak = trackPeak(right);
  if (leftPeak !== rightPeak) {
    return rightPeak - leftPeak;
  }
  if (left.id < right.id) {
    return -1;
  }
  if (left.id > right.id) {
    return 1;
  }
  return 0;
}

function ranked(store) {
  return Array.from(store.tracks.values()).sort(compareTracks);
}

function topK(store, k) {
  const ordered = ranked(store);
  const limit = k < ordered.length ? k : ordered.length;
  const rows = [];
  for (let index = 0; index < limit; index += 1) {
    rows.push({ rank: index + 1, track: ordered[index] });
  }
  return rows;
}

function bestTrack(store) {
  const ordered = ranked(store);
  if (ordered.length === 0) {
    return null;
  }
  return ordered[0];
}

function trackSummary(track) {
  const energy = trackEnergy(track);
  const peak = trackPeak(track);
  const count = track.samples.length;
  const rms = count > 0 ? isqrt(Math.floor(energy / count)) : 0;
  return { energy, peak, rms };
}

module.exports = {
  trackEnergy,
  trackPeak,
  ranked,
  topK,
  bestTrack,
  trackSummary,
};
