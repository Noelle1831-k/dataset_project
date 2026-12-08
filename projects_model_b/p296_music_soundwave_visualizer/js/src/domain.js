"use strict";

const STYLES = ["wave", "bar", "radial", "particle"];
const COLORS = ["amber", "cyan", "magenta", "lime", "ice"];
const STYLE_FACTORS = {
  wave: [9, 13, 6], bar: [6, 11, 10],
  radial: [11, 8, 8], particle: [5, 15, 7],
};
const COLOR_BIAS = { amber: 3, cyan: 7, magenta: 11, lime: 5, ice: 13 };
const STATUS_ACTIVE = "ACTIVE";

function checksum(trackId) {
  let total = 0;
  for (const char of trackId) {
    total = (total * 131 + char.codePointAt(0)) % 100003;
  }
  return total;
}

function makeTrack(trackId, bpm, duration, style, color, zoom) {
  if (!trackId || trackId.length > 16) throw new Error("ARG");
  if (!STYLES.includes(style) || !COLORS.includes(color)) {
    throw new Error("ARG");
  }
  if (bpm < 40 || bpm > 240) throw new Error("RANGE");
  if (duration < 1000 || duration > 600000) throw new Error("RANGE");
  if (zoom < 50 || zoom > 200) throw new Error("RANGE");
  return { trackId, bpm, duration, style, color, zoom, status: STATUS_ACTIVE };
}

function visualMetrics(track) {
  const seed = checksum(track.trackId);
  const factors = STYLE_FACTORS[track.style];
  const bias = COLOR_BIAS[track.color];
  const low = (track.bpm * 19 + Math.floor(seed / 7) + seed % 11 +
    bias * 11 + factors[0] * 13) % 1000;
  const mid = (Math.floor(track.duration / 100) + Math.floor(seed / 13) +
    factors[1] * 17 + track.zoom * 7 + bias * 5) % 1000;
  const high = (track.bpm * 7 + Math.floor(track.duration / 133) +
    Math.floor(seed / 29) + factors[2] * 19 + bias * 17) % 1000;
  const peak = Math.max(low, mid, high);
  const energy = low + mid + high;
  const complexity = factors[0] + factors[1] + factors[2];
  const factorTotal = complexity;
  const totalComplexity = factorTotal * 3 + bias +
    Math.floor((seed % 97) / 9);
  const raw = low * 5 + mid * 3 + high * 2 + track.bpm * 13 +
    track.zoom * 17 + bias * 29 + factorTotal * 31 + seed % 211;
  const score = Math.floor((raw * 10000) / 20000);
  let band = "mid";
  if (low >= mid && low >= high) band = "low";
  else if (high >= mid) band = "high";
  return {
    score, peak, energy, complexity: totalComplexity, band,
    low, mid, high,
  };
}

module.exports = {
  STYLES, COLORS, STYLE_FACTORS, COLOR_BIAS, STATUS_ACTIVE,
  checksum, makeTrack, visualMetrics,
};
