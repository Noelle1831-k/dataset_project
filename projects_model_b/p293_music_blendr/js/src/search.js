"use strict";

const { metricValue } = require("./metrics");

function compareTracks(metric) {
  return (left, right) => {
    const lv = metricValue(left, metric);
    const rv = metricValue(right, metric);
    if (lv !== rv) return rv - lv;
    if (left.id < right.id) return -1;
    if (left.id > right.id) return 1;
    return 0;
  };
}

function rankTracks(tracks, metric, limit) {
  const ordered = tracks.slice().sort(compareTracks(metric));
  return ordered.slice(0, limit).map((track, index) => ({
    position: index + 1,
    track,
    value: metricValue(track, metric),
  }));
}

function selectByEnergy(tracks, minimum) {
  return tracks.filter((track) => metricValue(track, "energy") >= minimum);
}

function selectBand(tracks, metric, low, high) {
  return tracks.filter((track) => {
    const value = metricValue(track, metric);
    return value >= low && value <= high;
  });
}

module.exports = { rankTracks, selectByEnergy, selectBand };
