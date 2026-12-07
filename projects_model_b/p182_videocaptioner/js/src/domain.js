"use strict";

const COLORS = ["WHITE", "YELLOW", "CYAN", "GREEN", "MAGENTA"];
const SORTS = ["conf", "start", "end", "track"];
const ORDERS = ["asc", "desc"];
const MAX_TRACKS = 256;
const MAX_CUES_PER_TRACK = 64;
const MAX_TOTAL_CUES = 6000;
const MAX_DURATION_MS = 100000000;
const MIN_SIZE = 4;
const MAX_SIZE = 144;
const MIN_CONF = 0;
const MAX_CONF = 10000;

function makeTrack(trackId, lang, durationMs, order) {
  return { trackId, lang, durationMs, order, cues: {} };
}

function makeCue(startMs, endMs, text, size, color, confidence) {
  return { startMs, endMs, text, size, color, confidence };
}

function cloneCue(cue) {
  return {
    startMs: cue.startMs,
    endMs: cue.endMs,
    text: cue.text,
    size: cue.size,
    color: cue.color,
    confidence: cue.confidence,
  };
}

function cueDuration(cue) {
  return cue.endMs - cue.startMs;
}

function cueCount(track) {
  return Object.keys(track.cues).length;
}

function averageConf(track) {
  const keys = Object.keys(track.cues);
  if (keys.length === 0) {
    return 0;
  }
  let total = 0;
  for (const key of keys) {
    total += track.cues[key].confidence;
  }
  return Math.floor(total / keys.length);
}

function totalDuration(track) {
  let total = 0;
  for (const key of Object.keys(track.cues)) {
    total += cueDuration(track.cues[key]);
  }
  return total;
}

function sortedStarts(track) {
  return Object.keys(track.cues).map(Number).sort((left, right) => left - right);
}

module.exports = {
  COLORS,
  SORTS,
  ORDERS,
  MAX_TRACKS,
  MAX_CUES_PER_TRACK,
  MAX_TOTAL_CUES,
  MAX_DURATION_MS,
  MIN_SIZE,
  MAX_SIZE,
  MIN_CONF,
  MAX_CONF,
  makeTrack,
  makeCue,
  cloneCue,
  cueDuration,
  cueCount,
  averageConf,
  totalDuration,
  sortedStarts,
};
