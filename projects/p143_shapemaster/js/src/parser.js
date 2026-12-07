"use strict";

const SHAPE_TYPES = ["rect", "circle", "tri", "poly"];
const MIN_COORD = -100000;
const MAX_COORD = 100000;
const MIN_SIZE = 1;
const MAX_SIZE = 10000;
const MAX_COLOR = 15;
const MAX_ID = 1000000;
const INT_CAP = 1000000000;

function tokenize(line) {
  const trimmed = line.trim();
  if (trimmed === "") {
    return [];
  }
  return trimmed.split(/\s+/);
}

function parseIntStrict(tok) {
  if (tok === undefined || tok === null || tok === "") {
    return null;
  }
  let idx = 0;
  let sign = 1;
  if (tok[0] === "+" || tok[0] === "-") {
    if (tok[0] === "-") {
      sign = -1;
    }
    idx = 1;
  }
  if (idx >= tok.length) {
    return null;
  }
  let value = 0;
  while (idx < tok.length) {
    const ch = tok.charCodeAt(idx);
    if (ch < 48 || ch > 57) {
      return null;
    }
    value = value * 10 + (ch - 48);
    if (value > INT_CAP) {
      return null;
    }
    idx += 1;
  }
  return sign * value;
}

function validId(value) {
  return value !== null && value >= 1 && value <= MAX_ID;
}

function validGroup(value) {
  return value !== null && value >= 1 && value <= MAX_ID;
}

function validCoord(value) {
  return value !== null && value >= MIN_COORD && value <= MAX_COORD;
}

function validSize(value) {
  return value !== null && value >= MIN_SIZE && value <= MAX_SIZE;
}

function validColor(value) {
  return value !== null && value >= 0 && value <= MAX_COLOR;
}

function validType(tok) {
  return SHAPE_TYPES.indexOf(tok) >= 0;
}

function parseAxis(tok) {
  return tok === "x" || tok === "y" ? tok : null;
}

function parseArgs(tokens, count) {
  if (tokens.length !== count) {
    return null;
  }
  const values = [];
  for (const tok of tokens) {
    const parsed = parseIntStrict(tok);
    if (parsed === null) {
      return null;
    }
    values.push(parsed);
  }
  return values;
}

function checkShapeArgs(args) {
  const [sid, x, y, w, h, color] = args;
  if (!validId(sid)) {
    return "RANGE";
  }
  if (!validCoord(x) || !validCoord(y)) {
    return "RANGE";
  }
  if (!validSize(w) || !validSize(h)) {
    return "RANGE";
  }
  if (!validColor(color)) {
    return "RANGE";
  }
  return null;
}

module.exports = {
  SHAPE_TYPES,
  MIN_COORD,
  MAX_COORD,
  MAX_ID,
  tokenize,
  parseIntStrict,
  validId,
  validGroup,
  validCoord,
  validSize,
  validColor,
  validType,
  parseAxis,
  parseArgs,
  checkShapeArgs,
};
