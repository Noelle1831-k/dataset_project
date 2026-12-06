"use strict";

const parser = require("./parser");
const storeModule = require("./store");

function lowerMedian(values) {
  if (values.length === 0) {
    return 0;
  }
  const ordered = values.slice();
  ordered.sort((a, b) => a - b);
  return ordered[Math.floor((ordered.length - 1) / 2)];
}

function computeStats(rows) {
  const count = rows.length;
  let totalDuration = 0;
  let totalScore = 0;
  let tempoSum = 0;
  let muted = 0;
  let minTempo = -1;
  let maxTempo = -1;
  const instruments = new Set();
  const durations = [];
  for (let i = 0; i < rows.length; i += 1) {
    const tr = rows[i];
    totalDuration += tr.duration;
    totalScore += storeModule.trackScore(tr);
    tempoSum += tr.tempo;
    durations.push(tr.duration);
    instruments.add(tr.instrument);
    if (tr.muted === 1) {
      muted += 1;
    }
    if (minTempo < 0 || tr.tempo < minTempo) {
      minTempo = tr.tempo;
    }
    if (maxTempo < 0 || tr.tempo > maxTempo) {
      maxTempo = tr.tempo;
    }
  }
  let meanTempo = 0;
  if (count > 0) {
    meanTempo = Math.floor(tempoSum / count);
  }
  if (minTempo < 0) {
    minTempo = 0;
  }
  if (maxTempo < 0) {
    maxTempo = 0;
  }
  return {
    count: count,
    total_duration: totalDuration,
    mean_tempo: meanTempo,
    median_duration: lowerMedian(durations),
    min_tempo: minTempo,
    max_tempo: maxTempo,
    muted: muted,
    instruments: instruments.size,
    total_score: totalScore,
  };
}

function formatStats(stats) {
  return (
    "STATS count=" +
    stats.count +
    " total_duration=" +
    stats.total_duration +
    " mean_tempo=" +
    stats.mean_tempo +
    " median_duration=" +
    stats.median_duration +
    " min_tempo=" +
    stats.min_tempo +
    " max_tempo=" +
    stats.max_tempo +
    " muted=" +
    stats.muted +
    " instruments=" +
    stats.instruments +
    " total_score=" +
    stats.total_score
  );
}

function doStats(store, tokens) {
  if (tokens.length !== 1) {
    return ["ERR " + parser.ERR_SYNTAX];
  }
  return [formatStats(computeStats(store.all()))];
}

module.exports = { lowerMedian, computeStats, formatStats, doStats };
