"use strict";

const ROTATIONS = [0, 90, 180, 270];
const DELTAS = [-270, -180, -90, 90, 180, 270];

function tokenize(line) {
  if (line === undefined || line === null) {
    return { cmd: null, args: [] };
  }
  const text = line.trim();
  if (text === "") {
    return { cmd: null, args: [] };
  }
  const parts = text.split(/\s+/);
  const cmd = parts[0].toUpperCase();
  const args = parts.slice(1);
  return { cmd, args };
}

function isInt(text) {
  if (text === undefined || text === null) {
    return false;
  }
  if (text.length === 0) {
    return false;
  }
  let body = text;
  if (body[0] === "+" || body[0] === "-") {
    body = body.slice(1);
  }
  if (body.length === 0) {
    return false;
  }
  for (let i = 0; i < body.length; i += 1) {
    const code = body.charCodeAt(i);
    if (code < 48 || code > 57) {
      return false;
    }
  }
  return true;
}

function toInt(text, fallback) {
  const missing = fallback === undefined ? null : fallback;
  if (!isInt(text)) {
    return missing;
  }
  const negative = text[0] === "-";
  const start = text[0] === "-" || text[0] === "+" ? 1 : 0;
  let value = 0;
  let i = start;
  while (i < text.length) {
    value = value * 10 + (text.charCodeAt(i) - 48);
    i += 1;
  }
  return negative ? -value : value;
}

function parsePositive(token) {
  const value = toInt(token, null);
  if (value === null || value <= 0) {
    return null;
  }
  return value;
}

function parseNonneg(token) {
  const value = toInt(token, null);
  if (value === null || value < 0) {
    return null;
  }
  return value;
}

function parseRotation(token) {
  const value = toInt(token, null);
  if (value === null) {
    return null;
  }
  const norm = ((value % 360) + 360) % 360;
  for (let i = 0; i < ROTATIONS.length; i += 1) {
    if (norm === ROTATIONS[i]) {
      return norm;
    }
  }
  return null;
}

function parseDelta(token) {
  const value = toInt(token, null);
  if (value === null) {
    return null;
  }
  for (let i = 0; i < DELTAS.length; i += 1) {
    if (value === DELTAS[i]) {
      return value;
    }
  }
  return null;
}

function expectCount(args, count) {
  if (!args) {
    return false;
  }
  return args.length === count;
}

function clampIndex(value, limit) {
  if (value === null || value === undefined) {
    return -1;
  }
  if (value < 0 || value >= limit) {
    return -1;
  }
  return value;
}

module.exports = {
  ROTATIONS,
  DELTAS,
  tokenize,
  isInt,
  toInt,
  parsePositive,
  parseNonneg,
  parseRotation,
  parseDelta,
  expectCount,
  clampIndex,
};
