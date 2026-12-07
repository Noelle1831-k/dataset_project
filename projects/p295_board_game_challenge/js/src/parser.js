"use strict";

const MIN_DIM = 2;
const MAX_ROWS = 20;
const MAX_COLS = 20;
const MIN_VALUE = 1;
const MAX_VALUE = 99;
const INT_PATTERN = /^[+-]?[0-9]{1,9}$/;
const SPACE_PATTERN = /[ \t\r\n\f\v]+/;

function tokenize(line) {
  const trimmed = line.replace(/^\s+/, "").replace(/\s+$/, "");
  if (trimmed === "") {
    return [];
  }
  const parts = trimmed.split(SPACE_PATTERN);
  const out = [];
  for (let i = 0; i < parts.length; i += 1) {
    if (parts[i] !== "") {
      out.push(parts[i]);
    }
  }
  return out;
}

function parseInteger(text) {
  if (typeof text !== "string") {
    return null;
  }
  if (!INT_PATTERN.test(text)) {
    return null;
  }
  const value = parseInt(text, 10);
  if (value !== value) {
    return null;
  }
  return value;
}

function parseArgs(tokens, expected) {
  if (tokens.length !== expected) {
    return null;
  }
  const out = [];
  for (let i = 0; i < tokens.length; i += 1) {
    const value = parseInteger(tokens[i]);
    if (value === null) {
      return null;
    }
    out.push(value);
  }
  return out;
}

function verbOf(tokens) {
  if (tokens.length === 0) {
    return "";
  }
  return tokens[0].toUpperCase();
}

function inBoard(rows, cols, r, c) {
  if (rows <= 0 || cols <= 0) {
    return false;
  }
  if (r < 0 || c < 0) {
    return false;
  }
  if (r >= rows || c >= cols) {
    return false;
  }
  return true;
}

function clamp(value, low, high) {
  if (value < low) {
    return low;
  }
  if (value > high) {
    return high;
  }
  return value;
}

function validDimension(value, maximum) {
  const cap = maximum === undefined ? MAX_ROWS : maximum;
  return value >= MIN_DIM && value <= cap;
}

function validValue(value) {
  return value >= MIN_VALUE && value <= MAX_VALUE;
}

module.exports = {
  MIN_DIM,
  MAX_ROWS,
  MAX_COLS,
  MIN_VALUE,
  MAX_VALUE,
  tokenize,
  parseInteger,
  parseArgs,
  verbOf,
  inBoard,
  clamp,
  validDimension,
  validValue,
};
