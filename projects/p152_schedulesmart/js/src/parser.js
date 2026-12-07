"use strict";

const MAX_ID_LEN = 12;
const MAX_NAME_LEN = 24;
const INT_LIMIT = 2147483647;

function splitTokens(line) {
  const trimmed = line.trim();
  if (trimmed === "") {
    return [];
  }
  return trimmed.split(/\s+/);
}

function isLower(ch) {
  const code = ch.charCodeAt(0);
  return code >= 97 && code <= 122;
}

function isDigit(ch) {
  const code = ch.charCodeAt(0);
  return code >= 48 && code <= 57;
}

function isUpper(ch) {
  const code = ch.charCodeAt(0);
  return code >= 65 && code <= 90;
}

function parseIntStrict(text) {
  if (text === null || text === undefined || text.length === 0) {
    return null;
  }
  let index = 0;
  let sign = 1;
  if (text[0] === "-") {
    sign = -1;
    index = 1;
  } else if (text[0] === "+") {
    index = 1;
  }
  let digits = 0;
  let value = 0;
  while (index < text.length) {
    const ch = text[index];
    if (!isDigit(ch)) {
      return null;
    }
    value = value * 10 + (ch.charCodeAt(0) - 48);
    if (value > INT_LIMIT) {
      return null;
    }
    digits += 1;
    index += 1;
  }
  if (digits === 0) {
    return null;
  }
  return sign * value;
}

function isValidId(text) {
  if (text.length < 1 || text.length > MAX_ID_LEN) {
    return false;
  }
  if (!isLower(text[0])) {
    return false;
  }
  for (let i = 0; i < text.length; i += 1) {
    const ch = text[i];
    if (isLower(ch) || isDigit(ch) || ch === "_") {
      continue;
    }
    return false;
  }
  return true;
}

function isValidName(text) {
  if (text.length < 1 || text.length > MAX_NAME_LEN) {
    return false;
  }
  for (let i = 0; i < text.length; i += 1) {
    const ch = text[i];
    if (isLower(ch) || isUpper(ch) || isDigit(ch) || ch === "_" || ch === "-") {
      continue;
    }
    return false;
  }
  return true;
}

function inRange(value, low, high) {
  if (value === null || value === undefined) {
    return false;
  }
  return value >= low && value <= high;
}

module.exports = {
  MAX_ID_LEN,
  MAX_NAME_LEN,
  splitTokens,
  parseIntStrict,
  isValidId,
  isValidName,
  inRange,
};
