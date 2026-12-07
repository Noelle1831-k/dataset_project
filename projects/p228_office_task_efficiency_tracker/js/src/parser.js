"use strict";

const MAX_INT = 1000000000;
const MAX_WORD = 32;

function isWord(token) {
  if (typeof token !== "string" || token.length === 0) {
    return false;
  }
  if (token.length > MAX_WORD) {
    return false;
  }
  let i = 0;
  while (i < token.length) {
    const code = token.charCodeAt(i);
    const lower = code >= 97 && code <= 122;
    const upper = code >= 65 && code <= 90;
    const digit = code >= 48 && code <= 57;
    if (!lower && !upper && !digit && code !== 95 && code !== 46 && code !== 45) {
      return false;
    }
    i += 1;
  }
  return true;
}

function tokenize(line) {
  const trimmed = line.trim();
  if (trimmed.length === 0) {
    return [];
  }
  return trimmed.split(/\s+/);
}

function parseInteger(token) {
  if (typeof token !== "string" || token.length === 0 || token.length > 12) {
    return null;
  }
  let i = 0;
  let sign = 1;
  if (token[0] === "-") {
    sign = -1;
    i = 1;
  } else if (token[0] === "+") {
    i = 1;
  }
  if (i >= token.length) {
    return null;
  }
  let total = 0;
  while (i < token.length) {
    const ch = token[i];
    if (ch < "0" || ch > "9") {
      return null;
    }
    total = total * 10 + (ch.charCodeAt(0) - 48);
    if (total > MAX_INT) {
      return null;
    }
    i += 1;
  }
  return sign * total;
}

function parseNonNegative(token) {
  const value = parseInteger(token);
  if (value === null || value < 0) {
    return null;
  }
  return value;
}

function parsePositive(token) {
  const value = parseInteger(token);
  if (value === null || value <= 0) {
    return null;
  }
  return value;
}

function parseFilter(token) {
  if (token === "*") {
    return { ok: true, value: null };
  }
  if (isWord(token)) {
    return { ok: true, value: token };
  }
  return { ok: false, value: null };
}

module.exports = {
  MAX_INT,
  MAX_WORD,
  tokenize,
  isWord,
  parseInteger,
  parseNonNegative,
  parsePositive,
  parseFilter
};
