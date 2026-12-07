"use strict";

// Layer entity factory, lifecycle constants and pure filter arithmetic.
const STATUS_LIVE = "LIVE";
const STATUS_ARCHIVED = "ARCHIVED";
const INTENSITY_MAX = 1000;
const DEFAULT_INTENSITY = 500;
const DEFAULT_PALETTE = 8;
const PALETTE_MOD = 16;
const DIM_MAX = 4096;
const STROKE_MAX = 100000;
const RANK_MAX = 50;
const SCORE_CAP = 10000;
const BONUS_CAP = 2000;

function createLayer(id, cols, rows, palette, seq) {
  return {
    id,
    cols,
    rows,
    palette,
    strokes: 0,
    intensity: DEFAULT_INTENSITY,
    filterCount: 0,
    filterTotal: 0,
    status: STATUS_LIVE,
    seq,
  };
}

function isLive(layer) {
  return layer.status === STATUS_LIVE;
}

function strokeDensity(layer) {
  const span = layer.cols + layer.rows;
  const value = Math.floor((layer.strokes * SCORE_CAP) / span);
  return value > SCORE_CAP ? SCORE_CAP : value;
}

function snapshot(layer) {
  return [layer.strokes, layer.intensity, layer.palette,
    layer.filterCount, layer.filterTotal];
}

function restore(layer, saved) {
  layer.strokes = saved[0];
  layer.intensity = saved[1];
  layer.palette = saved[2];
  layer.filterCount = saved[3];
  layer.filterTotal = saved[4];
}

function applyFilter(layer, kind, amount) {
  // Deterministic integer filter pass; palette wraps modulo 16.
  let intensity = layer.intensity;
  let palette = layer.palette;
  let total = layer.filterTotal;
  if (kind === "BLUR") {
    intensity = Math.max(0, intensity - Math.floor(amount / 4));
    total += Math.floor(amount / 3);
  } else if (kind === "SHARPEN") {
    intensity = Math.min(INTENSITY_MAX, intensity + Math.floor(amount / 2));
    total += amount;
  } else if (kind === "POSTERIZE") {
    palette = (palette + Math.floor(amount / 50)) % PALETTE_MOD;
    total += Math.floor(amount / 2);
  } else if (kind === "GRAIN") {
    total += Math.floor((amount * 2) / 3);
  } else {
    total += amount + Math.floor(amount / 4);
  }
  return { intensity, palette, filterTotal: total };
}

module.exports = {
  STATUS_LIVE,
  STATUS_ARCHIVED,
  INTENSITY_MAX,
  DEFAULT_PALETTE,
  PALETTE_MOD,
  DIM_MAX,
  STROKE_MAX,
  RANK_MAX,
  SCORE_CAP,
  BONUS_CAP,
  createLayer,
  isLive,
  strokeDensity,
  snapshot,
  restore,
  applyFilter,
};
