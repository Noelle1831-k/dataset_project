"use strict";
// Domain records and integer-only matte quality formulas.
const BG_STYLES = Object.freeze(["color", "blur", "gradient"]);
const STATES = Object.freeze(["ready", "edited"]);
const MAX_SIDE = 20000;
const IDENTIFIER_RE = /^[A-Za-z0-9_-]{1,24}$/;

function bounded(value, low, high) {
  if (value < low) return low;
  if (value > high) return high;
  return value;
}

function coverageBp(pixels, total) {
  return total > 0 ? Math.floor(pixels * 10000 / total) : 0;
}

function createPhoto(photoId, width, height, subjectPx, bgStyle) {
  const total = width * height;
  const initial = bounded(6000 + Math.floor(coverageBp(subjectPx, total) / 4),
    0, 10000);
  return {
    photo_id: photoId,
    width,
    height,
    subject_px: subjectPx,
    bg_style: bgStyle,
    state: "ready",
    score: initial,
    mask_px: subjectPx,
    radius: 0,
    tolerance: 0,
    version: 1,
  };
}

function clonePhoto(photo) {
  return { ...photo };
}

function totalPx(photo) {
  return photo.width * photo.height;
}

function scoreForMask(maskPx, subjectPx) {
  const gap = Math.abs(maskPx - subjectPx);
  const denominator = subjectPx > 0 ? subjectPx : 1;
  return bounded(10000 - Math.floor(gap * 10000 / denominator), 0, 10000);
}

function scoreAfterRefine(score, radius, tolerance) {
  const quality = bounded(5000 + tolerance * 40 + (20 - radius) * 100,
    0, 10000);
  return bounded(Math.floor((score * 2 + quality) / 3), 0, 10000);
}

function isIdentifier(value) {
  return typeof value === "string" && IDENTIFIER_RE.test(value);
}

module.exports = {
  BG_STYLES, STATES, MAX_SIDE, bounded, coverageBp, createPhoto, clonePhoto,
  totalPx, scoreForMask, scoreAfterRefine, isIdentifier,
};
