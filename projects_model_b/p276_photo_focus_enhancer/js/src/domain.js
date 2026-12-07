"use strict";

const LIMITS = {
  minDim: 1,
  maxDim: 4096,
  maxBase: 1000,
  maxSample: 1000,
  maxSamples: 64,
  maxStrength: 100,
  defaultStrength: 60,
  journalLimit: 16,
};
const SHARP_AT = 700;
const CLEAR_AT = 400;
const SOFT_AT = 200;
const FILTER_KEYS = ["score", "mean", "contrast"];
const ORDERS = ["asc", "desc"];

function clamp(value, low, high) {
  if (value < low) {
    return low;
  }
  if (value > high) {
    return high;
  }
  return value;
}

function divide(numerator, denominator) {
  const quotient = Math.trunc(numerator / denominator);
  return quotient === 0 ? 0 : quotient;
}

function verdictOf(score) {
  if (score >= SHARP_AT) {
    return "SHARP";
  }
  if (score >= CLEAR_AT) {
    return "CLEAR";
  }
  if (score >= SOFT_AT) {
    return "SOFT";
  }
  return "BLURRY";
}

function createAsset(ident, width, height, base, intensity) {
  return { ident, width, height, base, intensity, samples: [] };
}

function hasSamples(asset) {
  return asset.samples.length > 0;
}

module.exports = { LIMITS, FILTER_KEYS, ORDERS, clamp, divide, verdictOf,
  createAsset, hasSamples };
