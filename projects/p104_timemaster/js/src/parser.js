"use strict";

const ID_MAX = 16;
const NAME_MAX = 24;
const INT_MAX_LEN = 9;

function splitTokens(line) {
  const trimmed = line.trim();
  if (trimmed.length === 0) {
    return [];
  }
  return trimmed.split(/\s+/);
}

function isWord(token, limit) {
  if (token.length === 0 || token.length > limit) {
    return false;
  }
  let i = 0;
  while (i < token.length) {
    const ch = token[i];
    const lower = ch >= "a" && ch <= "z";
    const upper = ch >= "A" && ch <= "Z";
    const digit = ch >= "0" && ch <= "9";
    if (!(lower || upper || digit || ch === "_" || ch === "-")) {
      return false;
    }
    i += 1;
  }
  return true;
}

function isId(token) {
  return isWord(token, ID_MAX);
}

function isName(token) {
  return isWord(token, NAME_MAX);
}

function parseIntStrict(token) {
  if (token.length === 0 || token.length > INT_MAX_LEN) {
    return null;
  }
  let i = 0;
  let negative = false;
  if (token[0] === "-") {
    negative = true;
    i = 1;
    if (token.length === 1) {
      return null;
    }
  }
  let value = 0;
  while (i < token.length) {
    const ch = token[i];
    if (ch < "0" || ch > "9") {
      return null;
    }
    value = value * 10 + (ch.charCodeAt(0) - 48);
    i += 1;
  }
  if (negative) {
    value = -value;
  }
  return value;
}

function inRange(value, low, high) {
  if (value === null || value < low || value > high) {
    return false;
  }
  return true;
}

function parseRanged(token, low, high) {
  const value = parseIntStrict(token);
  if (!inRange(value, low, high)) {
    return null;
  }
  return value;
}

module.exports = {
  splitTokens,
  isWord,
  isId,
  isName,
  parseIntStrict,
  inRange,
  parseRanged,
};
