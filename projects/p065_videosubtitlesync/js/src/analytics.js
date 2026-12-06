"use strict";

const { parseIdent, arity } = require("./parser");
const { effectiveStart, effectiveEnd, effectiveDuration } = require("./store");

function collectMetrics(track) {
  const count = track.cues.length;
  if (count === 0) {
    return null;
  }
  let totalStart = 0;
  let totalDur = 0;
  let minStart = effectiveStart(track, track.cues[0]);
  let maxEnd = effectiveEnd(track, track.cues[0]);
  for (const cue of track.cues) {
    const es = effectiveStart(track, cue);
    const ee = effectiveEnd(track, cue);
    totalStart += es;
    totalDur += effectiveDuration(track, cue);
    if (es < minStart) {
      minStart = es;
    }
    if (ee > maxEnd) {
      maxEnd = ee;
    }
  }
  const meanStart = Math.floor(totalStart / count);
  const meanDur = Math.floor(totalDur / count);
  const threshold = meanDur * 2;
  let outliers = 0;
  for (const cue of track.cues) {
    if (effectiveDuration(track, cue) > threshold) {
      outliers += 1;
    }
  }
  return [count, minStart, maxEnd, meanStart, outliers];
}

function formatStats(track) {
  const metrics = collectMetrics(track);
  if (metrics === null) {
    return "STATS 0 0 0 0 0";
  }
  let body = "STATS " + metrics[0] + " " + metrics[1] + " " + metrics[2];
  body += " " + metrics[3] + " " + metrics[4];
  return body;
}

function doStats(store, args) {
  if (!arity(args, 1)) {
    return ["ERR ARGS"];
  }
  const tid = parseIdent(args[0]);
  if (tid === null) {
    return ["ERR ARGS"];
  }
  const track = store.find(tid);
  if (track === null) {
    return ["ERR NOENT"];
  }
  return [formatStats(track)];
}

function totalTimeline(store) {
  let acc = 0;
  for (const track of store.activeTracks()) {
    for (const cue of track.cues) {
      acc += effectiveDuration(track, cue);
    }
  }
  return acc;
}

module.exports = { collectMetrics, formatStats, doStats, totalTimeline };
