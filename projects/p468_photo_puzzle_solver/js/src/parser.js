"use strict";

const INT_LIMIT = 2000000000;
const ID_PATTERN = /^[A-Za-z0-9_]+$/;

function tokenize(line) {
  return line.trim().split(/\s+/);
}

function toInt(token) {
  if (token === undefined || token === null || token === "") {
    return null;
  }
  if (!/^[+-]?\d+$/.test(token)) {
    return null;
  }
  const negative = token[0] === "-";
  let start = token[0] === "+" || token[0] === "-" ? 1 : 0;
  let value = 0;
  while (start < token.length) {
    const digit = token.charCodeAt(start) - 48;
    value = value * 10 + digit;
    if (value > INT_LIMIT) {
      return null;
    }
    start += 1;
  }
  return negative ? -value : value;
}

function inRange(value, low, high) {
  return value !== null && value >= low && value <= high;
}

function validId(token) {
  if (token === undefined || token.length === 0 || token.length > 20) {
    return false;
  }
  return ID_PATTERN.test(token);
}

function validCategory(token) {
  return validId(token) && token.length <= 16;
}

function requireCount(tokens, expected) {
  return tokens.length === expected;
}

module.exports = {
  tokenize,
  toInt,
  inRange,
  validId,
  validCategory,
  requireCount,
};
