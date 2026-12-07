"use strict";

const MAX_ID_LEN = 16;
const MAX_DIGITS = 9;

function isSpace(ch) {
  return ch === " " || ch === "\t" || ch === "\r" || ch === "\n" || ch === "\f" || ch === "\v";
}

function isAlpha(ch) {
  return (ch >= "a" && ch <= "z") || (ch >= "A" && ch <= "Z");
}

function isDigit(ch) {
  return ch >= "0" && ch <= "9";
}

function tokenize(line) {
  const tokens = [];
  let i = 0;
  while (i < line.length) {
    while (i < line.length && isSpace(line[i])) {
      i += 1;
    }
    if (i >= line.length) {
      break;
    }
    let start = i;
    while (i < line.length && !isSpace(line[i])) {
      i += 1;
    }
    tokens.push(line.slice(start, i));
  }
  return tokens;
}

function parseInteger(token) {
  if (token === undefined || token.length === 0) {
    return null;
  }
  const negative = token[0] === "-";
  const start = (negative || token[0] === "+") ? 1 : 0;
  const body = token.slice(start);
  if (body.length === 0 || body.length > MAX_DIGITS) {
    return null;
  }
  let value = 0;
  for (let index = 0; index < body.length; index += 1) {
    const ch = body[index];
    if (!isDigit(ch)) {
      return null;
    }
    value = value * 10 + (ch.charCodeAt(0) - 48);
  }
  return negative ? -value : value;
}

function validId(token) {
  if (token === undefined || token.length === 0 || token.length > MAX_ID_LEN) {
    return false;
  }
  if (!isAlpha(token[0])) {
    return false;
  }
  let index = 1;
  while (index < token.length) {
    const ch = token[index];
    if (!(isAlpha(ch) || isDigit(ch) || ch === "_")) {
      return false;
    }
    index += 1;
  }
  return true;
}

function inRange(value, low, high) {
  if (value === null || value === undefined) {
    return false;
  }
  return value >= low && value <= high;
}

function arity(tokens, expected) {
  return tokens.length === expected;
}

module.exports = {
  MAX_ID_LEN,
  MAX_DIGITS,
  tokenize,
  parseInteger,
  validId,
  inRange,
  arity,
  isDigit,
};
