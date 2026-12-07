"use strict";

const MAX_ID = 16;
const MAX_TIME = 1000000;
const MAX_GAIN = 3000;
const MAX_INTENSITY = 10000;
const MAX_OVERLAYS = 64;
const FILTERS = ["none", "blur", "sepia", "mono", "vivid"];
const FILTER_WEIGHTS = { none: 0, blur: 200, sepia: 400, mono: 600, vivid: 800 };

function splitTokens(line) {
  return line.trim().split(/\s+/).filter((token) => token.length > 0);
}

function parseInteger(text) {
  if (!text || !/^[+-]?\d+$/.test(text)) {
    return null;
  }
  const value = Number(text);
  if (!Number.isSafeInteger(value)) {
    return null;
  }
  return value;
}

function parseBounded(text, low, high) {
  const value = parseInteger(text);
  if (value === null || value < low || value > high) {
    return null;
  }
  return value;
}

function validId(text) {
  return Boolean(text) && text.length <= MAX_ID && /^[A-Za-z0-9_]+$/.test(text);
}

function validKind(text) {
  return text === "V" || text === "A";
}

function validFilter(text) {
  return FILTERS.includes(text);
}

function truncDiv(numerator, denominator) {
  if (denominator === 0) {
    return 0;
  }
  return Math.trunc(numerator / denominator);
}

module.exports = {
  MAX_ID, MAX_TIME, MAX_GAIN, MAX_INTENSITY, MAX_OVERLAYS,
  FILTERS, FILTER_WEIGHTS, splitTokens, parseInteger, parseBounded,
  validId, validKind, validFilter, truncDiv,
};
