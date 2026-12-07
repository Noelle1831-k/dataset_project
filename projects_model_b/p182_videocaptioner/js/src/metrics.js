"use strict";

const { cueDuration, cueCount, averageConf, totalDuration } = require("./domain");

function aggregate(confidences) {
  const values = confidences.slice().sort((left, right) => left - right);
  const count = values.length;
  if (count === 0) {
    return { count: 0, total: 0, avg: 0, median: 0, p95: 0, outliers: 0, minimum: 0, maximum: 0 };
  }
  let total = 0;
  for (const value of values) {
    total += value;
  }
  const middle = Math.floor(count / 2);
  const median = count % 2 === 1
    ? values[middle]
    : Math.floor((values[middle - 1] + values[middle]) / 2);
  const p95 = values[Math.floor((95 * count + 99) / 100) - 1];
  const q1 = values[Math.floor((count + 3) / 4) - 1];
  const q3 = values[Math.floor((3 * count + 2) / 4) - 1];
  const iqr = q3 - q1;
  const low = q1 - Math.floor((3 * iqr) / 2);
  const high = q3 + Math.floor((3 * iqr) / 2);
  let outliers = 0;
  for (const value of values) {
    if (value < low || value > high) {
      outliers += 1;
    }
  }
  return {
    count,
    total,
    avg: Math.floor(total / count),
    median,
    p95,
    outliers,
    minimum: values[0],
    maximum: values[count - 1],
  };
}

function cueLine(track, cue) {
  return `CUE track=${track.trackId} start=${cue.startMs} end=${cue.endMs} ` +
    `dur=${cueDuration(cue)} conf=${cue.confidence} size=${cue.size} ` +
    `color=${cue.color} text=${cue.text}`;
}

function summaryLine(tracks, cues, totalDurationMs, agg) {
  return `OK REPORT tracks=${tracks} cues=${cues} total_duration_ms=${totalDurationMs} ` +
    `avg_conf=${agg.avg} median_conf=${agg.median} p95_conf=${agg.p95} ` +
    `outliers=${agg.outliers}`;
}

function trackLine(track, agg) {
  return `OK REPORT track=${track.trackId} lang=${track.lang} ` +
    `duration_ms=${track.durationMs} cues=${cueCount(track)} ` +
    `total_duration_ms=${totalDuration(track)} avg_conf=${agg.avg} ` +
    `median_conf=${agg.median} min_conf=${agg.minimum} max_conf=${agg.maximum}`;
}

function rankLine(position, track) {
  return `RANK pos=${position} track=${track.trackId} cues=${cueCount(track)} ` +
    `avg_conf=${averageConf(track)} total_duration_ms=${totalDuration(track)}`;
}

module.exports = { aggregate, cueLine, summaryLine, trackLine, rankLine };
