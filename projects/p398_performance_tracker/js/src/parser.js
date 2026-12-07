"use strict";

const INT_MIN = -2147483648;
const INT_MAX = 2147483647;
const SPEED = 0;
const AGILITY = 1;
const ACCURACY = 2;
const TOTAL = 3;
const METRIC_KEYS = ["speed", "agility", "accuracy", "total"];

function splitLine(line) {
  const trimmed = line.trim();
  if (trimmed.length === 0) {
    return [];
  }
  return trimmed.split(/\s+/).filter((token) => token.length > 0);
}

function parseInteger(token) {
  if (token === undefined || token === null || token === "") {
    return null;
  }
  if (!/^[+-]?\d+$/.test(token)) {
    return null;
  }
  const value = Number(token);
  if (!Number.isInteger(value) || value < INT_MIN || value > INT_MAX) {
    return null;
  }
  return value;
}

function parseBounded(token, low, high) {
  const value = parseInteger(token);
  if (value === null || value < low || value > high) {
    return null;
  }
  return value;
}

function parseMetric(token, allowTotal = true) {
  const limit = allowTotal ? METRIC_KEYS.length : TOTAL;
  for (let index = 0; index < limit; index += 1) {
    if (token === METRIC_KEYS[index]) {
      return index;
    }
  }
  return null;
}

function metricName(index) {
  return METRIC_KEYS[index];
}

function metricLimit(index) {
  return index === TOTAL ? 300 : 100;
}

function validName(name) {
  return typeof name === "string" && /^[A-Za-z0-9_-]{1,31}$/.test(name);
}

module.exports = {
  INT_MIN,
  INT_MAX,
  SPEED,
  AGILITY,
  ACCURACY,
  TOTAL,
  splitLine,
  parseInteger,
  parseBounded,
  parseMetric,
  metricName,
  metricLimit,
  validName,
};
