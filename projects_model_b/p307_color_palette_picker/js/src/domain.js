"use strict";

const MAX_PROJECTS = 32;
const MAX_COLORS = 64;
const MIN_WEIGHT = 1;
const MAX_WEIGHT = 1000;
const MAX_PALETTE = 8;

function channelHex(value) {
  return value.toString(16).toUpperCase().padStart(2, "0");
}

function createColor(hex, weight) {
  const r = parseInt(hex.slice(0, 2), 16);
  const g = parseInt(hex.slice(2, 4), 16);
  const b = parseInt(hex.slice(4, 6), 16);
  const lum = Math.floor((r * 299 + g * 587 + b * 114) / 1000);
  const bucket = (r * 3 + g * 5 + b * 7) % 16;
  const complement = channelHex(255 - r) + channelHex(255 - g) + channelHex(255 - b);
  return { hex, weight, r, g, b, lum, bucket, complement };
}

function buildColor(hex, weight) {
  if (hex === null || weight === null) {
    return null;
  }
  if (weight < MIN_WEIGHT || weight > MAX_WEIGHT) {
    return null;
  }
  return createColor(hex, weight);
}

function rebuild(hex, weight) {
  return createColor(hex, weight);
}

function swatchLabel(color) {
  return `${color.hex}:${color.weight}`;
}

function swatchTriplet(color) {
  return `${color.hex}:${color.weight}:${color.complement}`;
}

function weightInRange(value) {
  return value !== null && value >= MIN_WEIGHT && value <= MAX_WEIGHT;
}

module.exports = {
  MAX_PROJECTS,
  MAX_COLORS,
  MIN_WEIGHT,
  MAX_WEIGHT,
  MAX_PALETTE,
  createColor,
  buildColor,
  rebuild,
  swatchLabel,
  swatchTriplet,
  weightInRange,
};
