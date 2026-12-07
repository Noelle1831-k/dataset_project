"use strict";

const MAX_ID_LEN = 16;
const INT_LIMIT = 1000000;
const INT_DIGITS = 12;

function splitTokens(line) {
  return line.trim().split(/\s+/);
}

function countArgs(tokens, expected) {
  return tokens.length === expected;
}

function parseInteger(token) {
  if (token === undefined || token.length === 0) {
    return null;
  }
  if (token.length > INT_DIGITS) {
    return null;
  }
  let start = 0;
  if (token[0] === "+" || token[0] === "-") {
    start = 1;
  }
  if (start >= token.length) {
    return null;
  }
  for (let index = start; index < token.length; index += 1) {
    const code = token.charCodeAt(index);
    if (code < 48 || code > 57) {
      return null;
    }
  }
  const value = Number(token);
  if (value < -INT_LIMIT || value > INT_LIMIT) {
    return null;
  }
  return value;
}

function parseBounded(token, low, high) {
  const value = parseInteger(token);
  if (value === null) {
    return null;
  }
  if (value < low || value > high) {
    return null;
  }
  return value;
}

function validId(token) {
  if (token === undefined || token.length < 1 || token.length > MAX_ID_LEN) {
    return false;
  }
  let index = 0;
  while (index < token.length) {
    const code = token.charCodeAt(index);
    const lower = code >= 97 && code <= 122;
    const upper = code >= 65 && code <= 90;
    const digit = code >= 48 && code <= 57;
    if (!lower && !upper && !digit && code !== 95 && code !== 45) {
      return false;
    }
    index += 1;
  }
  return true;
}

module.exports = {
  MAX_ID_LEN,
  INT_LIMIT,
  splitTokens,
  countArgs,
  parseInteger,
  parseBounded,
  validId,
};
