"use strict";

const { tierFor } = require("./domain");

function meanInt(values) {
  if (values.length === 0) {
    return 0;
  }
  let total = 0;
  for (const value of values) {
    total += value;
  }
  return Math.floor(total / values.length);
}

function lowerMedian(values) {
  if (values.length === 0) {
    return 0;
  }
  const ordered = values.slice().sort((left, right) => left - right);
  return ordered[Math.floor((ordered.length - 1) / 2)];
}

function percentile90(values) {
  if (values.length === 0) {
    return 0;
  }
  const ordered = values.slice().sort((left, right) => left - right);
  const index = Math.floor((ordered.length * 90 + 99) / 100) - 1;
  return ordered[Math.max(0, index)];
}

function summarize(tracks) {
  const confidences = tracks.map((track) => track.confidence);
  return {
    count: tracks.length,
    meanConfidence: meanInt(confidences),
    medianConfidence: lowerMedian(confidences),
    p90Confidence: percentile90(confidences),
    high: tracks.filter((track) => track.confidence >= 8500).length,
  };
}

function renderSummary(summary) {
  return `SUMMARY count=${summary.count} mean_confidence=${summary.meanConfidence} ` +
    `median_confidence=${summary.medianConfidence} p90_confidence=${summary.p90Confidence} ` +
    `high=${summary.high}`;
}

function renderTrack(track) {
  return `TRACK ${track.id} genre=${track.genre} confidence=${track.confidence} ` +
    `energy=${track.energy} tempo=${track.tempo} tier=${tierFor(track.confidence)}`;
}

module.exports = { meanInt, lowerMedian, percentile90, summarize, renderSummary, renderTrack };
