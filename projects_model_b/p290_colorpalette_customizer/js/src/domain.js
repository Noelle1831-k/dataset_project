"use strict";

const MIN_CHANNEL = 0;
const MAX_CHANNEL = 100;
const MAX_HUE = 359;
const DEFAULT_CONTRAST = 50;
const ID_LIMIT = 16;
const METRIC_NAMES = ["vibrancy", "sat", "light", "hue", "contrast"];

class DomainError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function validId(text) {
  // Short ASCII identifiers keep command output and lexicographic ties portable.
  if (typeof text !== "string" || text.length < 1 || text.length > ID_LIMIT) {
    return false;
  }
  for (let index = 0; index < text.length; index += 1) {
    const code = text.charCodeAt(index);
    const digit = code >= 48 && code <= 57;
    const upper = code >= 65 && code <= 90;
    const lower = code >= 97 && code <= 122;
    if (!digit && !upper && !lower && code !== 95 && code !== 45) {
      return false;
    }
  }
  return true;
}

function checkedId(text) {
  if (!validId(text)) {
    throw new DomainError("BAD_ARG");
  }
  return text;
}

function clamp(value, low = MIN_CHANNEL, high = MAX_CHANNEL) {
  if (value < low) {
    return low;
  }
  if (value > high) {
    return high;
  }
  return value;
}

function createColor(ident, hue, sat, light, contrast = DEFAULT_CONTRAST) {
  // Entity construction is the single validation gate for all callers.
  checkedId(ident);
  if (hue < 0 || hue > MAX_HUE) {
    throw new DomainError("RANGE");
  }
  for (const value of [sat, light, contrast]) {
    if (value < MIN_CHANNEL || value > MAX_CHANNEL) {
      throw new DomainError("RANGE");
    }
  }
  return { ident, hue, sat, light, contrast };
}

function adjustColor(color, hueDelta = 0, satDelta = 0, lightDelta = 0, contrastDelta = 0) {
  const hue = ((color.hue + hueDelta) % 360 + 360) % 360;
  const sat = clamp(color.sat + satDelta);
  const light = clamp(color.light + lightDelta);
  const contrast = clamp(color.contrast + contrastDelta);
  return { ident: color.ident, hue, sat, light, contrast };
}

function vibrancy(color) {
  return 2 * color.sat + color.contrast + (100 - Math.abs(color.light - 50));
}

function validateMetric(metric) {
  if (!METRIC_NAMES.includes(metric)) {
    throw new DomainError("BAD_ARG");
  }
}

function metricValue(color, metric) {
  // Ranking metric resolution is intentionally closed rather than reflective.
  validateMetric(metric);
  if (metric === "vibrancy") return vibrancy(color);
  if (metric === "sat") return color.sat;
  if (metric === "light") return color.light;
  if (metric === "hue") return color.hue;
  if (metric === "contrast") return color.contrast;
  throw new DomainError("BAD_ARG");
}

module.exports = {
  MIN_CHANNEL, MAX_CHANNEL, MAX_HUE, DEFAULT_CONTRAST, ID_LIMIT,
  DomainError, validId, checkedId, clamp, createColor, adjustColor, vibrancy,
  metricValue, validateMetric, METRIC_NAMES,
};
