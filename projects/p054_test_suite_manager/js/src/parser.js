"use strict";

const MAX_ID_LEN = 24;
const INT_LIMIT = 2147483647;

function splitLine(line) {
  const stripped = line.trim();
  if (stripped === "") {
    return [];
  }
  return stripped.split(/\s+/).filter((piece) => piece.length > 0);
}

function parseUint(token) {
  if (token === undefined || token === null || token === "") {
    return null;
  }
  if (token.length > 12) {
    return null;
  }
  for (const ch of token) {
    if (ch < "0" || ch > "9") {
      return null;
    }
  }
  if (token.length > 1 && token[0] === "0") {
    return null;
  }
  const value = Number(token);
  if (value < 0 || value > INT_LIMIT) {
    return null;
  }
  return value;
}

function parseUintPair(first, second) {
  const a = parseUint(first);
  const b = parseUint(second);
  if (a === null || b === null) {
    return null;
  }
  return [a, b];
}

function parseRange(token, low, high) {
  const value = parseUint(token);
  if (value === null) {
    return null;
  }
  if (value < low || value > high) {
    return null;
  }
  return value;
}

function validId(token) {
  if (token === undefined || token === null) {
    return false;
  }
  if (token.length === 0 || token.length > MAX_ID_LEN) {
    return false;
  }
  return /^[A-Za-z0-9_-]+$/.test(token);
}

function commandName(token) {
  if (token === undefined || token === null) {
    return "";
  }
  return token.toUpperCase();
}

module.exports = {
  MAX_ID_LEN,
  INT_LIMIT,
  splitLine,
  parseUint,
  parseUintPair,
  parseRange,
  validId,
  commandName,
};
