"use strict";

const MAX_IDENT_LEN = 16;
const INT_MIN = -1000000000;
const INT_MAX = 1000000000;

function splitFields(line) {
  return line
    .trim()
    .split(/\s+/)
    .filter((token) => token.length > 0);
}

function parseInteger(token, lo, hi) {
  if (token === undefined || token === null || token.length === 0) {
    return null;
  }
  let start = 0;
  if (token[0] === "-") {
    start = 1;
  }
  if (start === token.length) {
    return null;
  }
  for (let i = start; i < token.length; i += 1) {
    const ch = token[i];
    if (ch < "0" || ch > "9") {
      return null;
    }
  }
  const value = Number(token);
  if (!Number.isFinite(value)) {
    return null;
  }
  if (value < lo || value > hi) {
    return null;
  }
  return value;
}

function parseBounded(token) {
  return parseInteger(token, INT_MIN, INT_MAX);
}

function validIdent(token) {
  if (token === undefined || token === null) {
    return false;
  }
  if (token.length === 0 || token.length > MAX_IDENT_LEN) {
    return false;
  }
  for (let i = 0; i < token.length; i += 1) {
    const ch = token[i];
    if (ch >= "a" && ch <= "z") {
      continue;
    }
    if (ch >= "A" && ch <= "Z") {
      continue;
    }
    if (ch >= "0" && ch <= "9") {
      continue;
    }
    if (ch === "_" || ch === "-") {
      continue;
    }
    return false;
  }
  return true;
}

module.exports = {
  MAX_IDENT_LEN,
  INT_MIN,
  INT_MAX,
  splitFields,
  parseInteger,
  parseBounded,
  validIdent,
};
