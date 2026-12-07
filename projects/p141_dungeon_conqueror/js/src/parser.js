"use strict";

function tokenize(line) {
  const trimmed = line.trim();
  if (trimmed === "") {
    return [];
  }
  return trimmed.split(/\s+/);
}

function parseInteger(token) {
  if (token === undefined || token === null || token === "") {
    return null;
  }
  if (!/^[+-]?\d+$/.test(token)) {
    return null;
  }
  const value = Number(token);
  if (!Number.isSafeInteger(value)) {
    return null;
  }
  return value;
}

function inRange(value, low, high) {
  return value >= low && value <= high;
}

function validId(token) {
  if (token === undefined || token === null) {
    return false;
  }
  if (token.length < 1 || token.length > 16) {
    return false;
  }
  for (let i = 0; i < token.length; i += 1) {
    const ch = token[i];
    const lower = ch >= "a" && ch <= "z";
    const upper = ch >= "A" && ch <= "Z";
    const digit = ch >= "0" && ch <= "9";
    if (!(lower || upper || digit || ch === "_")) {
      return false;
    }
  }
  return true;
}

function expectCount(tokens, expected) {
  return tokens.length === expected;
}

module.exports = { tokenize, parseInteger, inRange, validId, expectCount };
