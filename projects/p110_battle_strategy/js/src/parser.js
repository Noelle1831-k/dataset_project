"use strict";

const MAX_INT_TEXT = 12;
const INT_LIMIT = 1000000;
const NAME_RE = /^[A-Za-z0-9_-]+$/;

function tokenize(line) {
  const stripped = line.trim();
  if (stripped.length === 0) {
    return [];
  }
  return stripped.split(/\s+/);
}

function parseNumber(text) {
  if (text === undefined || text === null) {
    return null;
  }
  if (text.length === 0 || text.length > MAX_INT_TEXT) {
    return null;
  }
  let start = 0;
  if (text[0] === "-") {
    if (text.length === 1) {
      return null;
    }
    start = 1;
  }
  let i = start;
  while (i < text.length) {
    const code = text.charCodeAt(i);
    if (code < 48 || code > 57) {
      return null;
    }
    i += 1;
  }
  const value = Number(text);
  if (!Number.isInteger(value) || value < -INT_LIMIT || value > INT_LIMIT) {
    return null;
  }
  return value;
}

function parsePositive(text) {
  const value = parseNumber(text);
  if (value === null || value <= 0) {
    return null;
  }
  return value;
}

function parseNonNegative(text) {
  const value = parseNumber(text);
  if (value === null || value < 0) {
    return null;
  }
  return value;
}

function validName(text) {
  if (text === undefined || text.length === 0 || text.length > 31) {
    return false;
  }
  return NAME_RE.test(text);
}

module.exports = { tokenize, parseNumber, parsePositive, parseNonNegative, validName };
