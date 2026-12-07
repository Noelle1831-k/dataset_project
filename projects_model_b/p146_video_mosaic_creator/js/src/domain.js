"use strict";

const MIN_DURATION_MS = 100;
const MAX_DURATION_MS = 60000;
const MIN_MOTION = 0;
const MAX_MOTION = 1000;
const MIN_GRID = 1;
const MAX_GRID = 12;
const MAX_CELLS = 144;
const MAX_CLIPS = 200;
const MIN_SPEED_BP = 100;
const MAX_SPEED_BP = 40000;
const SPEED_UNIT = 10000;
const TAG_ANY = "*";

function createClip(clipId, durationMs, motion, tag) {
  return Object.freeze({
    clipId,
    durationMs,
    motion,
    tag,
  });
}

function capacity(rows, cols) {
  return rows * cols;
}

function effectiveMs(durationMs, speedBp) {
  return Math.floor((durationMs * SPEED_UNIT) / speedBp);
}

function average(total, count) {
  if (count <= 0) {
    return 0;
  }
  return Math.floor(total / count);
}

function motionBand(motion) {
  if (motion >= 700) {
    return "high";
  }
  if (motion >= 300) {
    return "mid";
  }
  return "low";
}

function fitsGrid(rows, cols) {
  if (rows < MIN_GRID || rows > MAX_GRID) {
    return false;
  }
  if (cols < MIN_GRID || cols > MAX_GRID) {
    return false;
  }
  return capacity(rows, cols) <= MAX_CELLS;
}

module.exports = {
  MIN_DURATION_MS,
  MAX_DURATION_MS,
  MIN_MOTION,
  MAX_MOTION,
  MIN_GRID,
  MAX_GRID,
  MAX_CELLS,
  MAX_CLIPS,
  MIN_SPEED_BP,
  MAX_SPEED_BP,
  SPEED_UNIT,
  TAG_ANY,
  createClip,
  capacity,
  effectiveMs,
  average,
  motionBand,
  fitsGrid,
};
