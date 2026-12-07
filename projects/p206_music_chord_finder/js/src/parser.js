"use strict";

const QUALITIES = ["maj", "min", "dim", "aug", "sus4", "dom7", "min7", "maj7"];

function tokenize(line) {
  const text = line.trim();
  if (!text || text.startsWith("#")) {
    return [];
  }
  return text.split(/\s+/);
}

function isIdentifier(token) {
  if (typeof token !== "string" || token.length < 1 || token.length > 16) {
    return false;
  }
  return /^[A-Za-z0-9_-]+$/.test(token);
}

function parseIntStrict(token) {
  if (typeof token !== "string" || token.length === 0) {
    return null;
  }
  let body = token;
  if (token[0] === "+" || token[0] === "-") {
    body = token.slice(1);
  }
  if (body.length === 0 || body.length > 10) {
    return null;
  }
  if (!/^[0-9]+$/.test(body)) {
    return null;
  }
  const value = Number(token);
  if (!Number.isFinite(value) || value < -2147483647 || value > 2147483647) {
    return null;
  }
  return value;
}

function inRange(value, low, high) {
  return value >= low && value <= high;
}

function qualityIndex(name) {
  return QUALITIES.indexOf(name);
}

function parsePitchClasses(token) {
  if (typeof token !== "string" || token.length === 0) {
    return null;
  }
  const fields = token.split(",");
  if (fields.length < 1 || fields.length > 6) {
    return null;
  }
  const pitches = [];
  const seen = {};
  for (let i = 0; i < fields.length; i += 1) {
    const value = parseIntStrict(fields[i]);
    if (value === null || !inRange(value, 0, 11)) {
      return null;
    }
    if (seen[value] === true) {
      return null;
    }
    seen[value] = true;
    pitches.push(value);
  }
  return pitches;
}

module.exports = {
  QUALITIES,
  tokenize,
  isIdentifier,
  parseIntStrict,
  inRange,
  qualityIndex,
  parsePitchClasses,
};
