"use strict";

const { computeMetrics, renderWave } = require("./query");
const { bestTrack, trackPeak } = require("./ranking");

function showLines(track) {
  const metrics = computeMetrics(track);
  const head =
    "TRACK " +
    track.id +
    " " +
    track.title +
    " " +
    track.style +
    " rate=" +
    track.rate +
    " zoom=" +
    track.zoom +
    " pan=" +
    track.pan +
    " rot=" +
    track.rot;
  const metric =
    "METRIC count=" +
    metrics.count +
    " peak=" +
    metrics.peak +
    " energy=" +
    metrics.energy +
    " mean=" +
    metrics.mean +
    " rms=" +
    metrics.rms +
    " zcr=" +
    metrics.zcr +
    " crest=" +
    metrics.crest +
    " median=" +
    metrics.median;
  const wave = "WAVE " + track.id + " " + renderWave(track);
  return [head, metric, wave];
}

function statsLine(store) {
  const count = store.tracks.size;
  let totalSamples = 0;
  let totalEnergy = 0;
  let peak = 0;
  for (const track of store.tracks.values()) {
    totalSamples += track.samples.length;
    for (const value of track.samples) {
      totalEnergy += value * value;
    }
    const current = trackPeak(track);
    if (current > peak) {
      peak = current;
    }
  }
  const avgCount = count > 0 ? Math.floor(totalSamples / count) : 0;
  const best = bestTrack(store);
  const topId = best !== null ? best.id : "-";
  return (
    "STATS tracks=" +
    count +
    " samples=" +
    totalSamples +
    " energy=" +
    totalEnergy +
    " peak=" +
    peak +
    " avg_count=" +
    avgCount +
    " top=" +
    topId
  );
}

module.exports = {
  showLines,
  statsLine,
};
