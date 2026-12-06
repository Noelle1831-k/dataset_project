"use strict";

const MAX_MINUTES = 1440;
const MAX_ID_LEN = 24;
const MAX_DIGITS = 9;

function tokenize(line) {
  const trimmed = line.trim();
  if (trimmed.length === 0) {
    return [];
  }
  return trimmed.split(/\s+/);
}

function parseInteger(text) {
  if (text === undefined || text === null || text.length === 0) {
    return null;
  }
  let start = 0;
  if (text[0] === "-") {
    start = 1;
  }
  if (start >= text.length) {
    return null;
  }
  let digits = 0;
  let value = 0;
  for (let index = start; index < text.length; index += 1) {
    const ch = text[index];
    if (ch < "0" || ch > "9") {
      return null;
    }
    if (digits >= MAX_DIGITS) {
      return null;
    }
    value = value * 10 + (ch.charCodeAt(0) - 48);
    digits += 1;
  }
  if (text[0] === "-") {
    value = -value;
  }
  return value;
}

function parseBounded(text, low, high) {
  const value = parseInteger(text);
  if (value === null) {
    return null;
  }
  if (value < low || value > high) {
    return null;
  }
  return value;
}

function validName(text, limit) {
  if (text === undefined || text === null) {
    return false;
  }
  if (text.length < 1 || text.length > limit) {
    return false;
  }
  for (let index = 0; index < text.length; index += 1) {
    const ch = text[index];
    const lower = ch >= "a" && ch <= "z";
    const upper = ch >= "A" && ch <= "Z";
    const digit = ch >= "0" && ch <= "9";
    if (lower || upper || digit) {
      continue;
    }
    if (ch === "-" || ch === "_") {
      continue;
    }
    return false;
  }
  return true;
}

function validId(text) {
  return validName(text, MAX_ID_LEN);
}

function validCategory(text) {
  return validName(text, MAX_ID_LEN);
}

module.exports = {
  MAX_MINUTES,
  tokenize,
  parseInteger,
  parseBounded,
  validId,
  validCategory,
};
