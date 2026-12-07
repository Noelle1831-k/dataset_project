"use strict";

const MAX_INT = 1000000000;

function tokenize(line) {
  const stripped = line.trim();
  if (stripped.length === 0) {
    return [];
  }
  return stripped.split(/\s+/);
}

function parseIntToken(token, upper = MAX_INT) {
  if (typeof token !== "string" || token.length === 0 || token.length > 10) {
    return null;
  }
  for (let index = 0; index < token.length; index += 1) {
    const code = token.charCodeAt(index);
    if (code < 48 || code > 57) {
      return null;
    }
  }
  let value = 0;
  for (let index = 0; index < token.length; index += 1) {
    value = value * 10 + token.charCodeAt(index) - 48;
    if (value > upper) {
      return null;
    }
  }
  return value;
}

function validId(token) {
  if (typeof token !== "string" || token.length < 1 || token.length > 16) {
    return false;
  }
  for (let index = 0; index < token.length; index += 1) {
    const code = token.charCodeAt(index);
    const digit = code >= 48 && code <= 57;
    const upper = code >= 65 && code <= 90;
    const lower = code >= 97 && code <= 122;
    const extra = code === 95 || code === 45;
    if (!(digit || upper || lower || extra)) {
      return false;
    }
  }
  return true;
}

function validLine(token) {
  if (typeof token !== "string" || token.length < 1 || token.length > 8) {
    return false;
  }
  for (let index = 0; index < token.length; index += 1) {
    const code = token.charCodeAt(index);
    const digit = code >= 48 && code <= 57;
    const upper = code >= 65 && code <= 90;
    const lower = code >= 97 && code <= 122;
    if (!(digit || upper || lower)) {
      return false;
    }
  }
  return true;
}

function validMode(token, allowAny = false) {
  if (allowAny && token === "*") {
    return true;
  }
  return token === "bus" || token === "train" || token === "taxi";
}

function inRange(value, low, high) {
  return value !== null && value >= low && value <= high;
}

module.exports = {
  MAX_INT,
  tokenize,
  parseIntToken,
  validId,
  validLine,
  validMode,
  inRange,
};
