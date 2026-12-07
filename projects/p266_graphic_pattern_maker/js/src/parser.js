"use strict";

const MAX_SIDE = 64;
const MAX_PATTERN_SIDE = 8;
const MAX_CELLS = 4096;
const INT_LIMIT = 1000000000;
const ROTATIONS = [0, 90, 180, 270];

function tokenize(line) {
  const trimmed = line.trim();
  if (trimmed.length === 0) {
    return [];
  }
  return trimmed.split(/\s+/);
}

function allDigits(body) {
  if (body.length === 0) {
    return false;
  }
  for (let i = 0; i < body.length; i += 1) {
    const code = body.charCodeAt(i);
    if (code < 48 || code > 57) {
      return false;
    }
    continue;
  }
  return true;
}

function parseInteger(token) {
  if (token === undefined || token === null) {
    return { ok: false, value: 0 };
  }
  let body = String(token);
  let sign = 1;
  if (body.startsWith("-")) {
    sign = -1;
    body = body.slice(1);
  }
  if (!allDigits(body)) {
    return { ok: false, value: 0 };
  }
  let value = 0;
  for (let i = 0; i < body.length; i += 1) {
    value = value * 10 + (body.charCodeAt(i) - 48);
  }
  value = value * sign;
  if (value > INT_LIMIT || value < INT_LIMIT * -1) {
    return { ok: false, value: 0 };
  }
  return { ok: true, value: value };
}

function parseUnsigned(token) {
  const parsed = parseInteger(token);
  if (!parsed.ok || parsed.value < 0) {
    return { ok: false, value: 0 };
  }
  return parsed;
}

function inRange(value, low, high) {
  return value >= low && value <= high;
}

function validColor(value) {
  return inRange(value, 0, 9);
}

function validRotation(value) {
  for (let i = 0; i < ROTATIONS.length; i += 1) {
    if (ROTATIONS[i] === value) {
      return true;
    }
  }
  return false;
}

function validDims(width, height) {
  if (!inRange(width, 1, MAX_SIDE) || !inRange(height, 1, MAX_SIDE)) {
    return false;
  }
  return width * height <= MAX_CELLS;
}

function validPatternDims(width, height) {
  if (!inRange(width, 1, MAX_PATTERN_SIDE)) {
    return false;
  }
  return inRange(height, 1, MAX_PATTERN_SIDE);
}

function parseCells(text, count) {
  if (text === undefined || text.length !== count) {
    return null;
  }
  const cells = [];
  for (let i = 0; i < text.length; i += 1) {
    const code = text.charCodeAt(i);
    if (code < 48 || code > 57) {
      return null;
    }
    cells.push(code - 48);
  }
  return cells;
}

module.exports = {
  MAX_SIDE,
  MAX_PATTERN_SIDE,
  MAX_CELLS,
  tokenize,
  parseInteger,
  parseUnsigned,
  inRange,
  validColor,
  validRotation,
  validDims,
  validPatternDims,
  parseCells,
};
