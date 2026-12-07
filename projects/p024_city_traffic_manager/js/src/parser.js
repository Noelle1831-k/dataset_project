"use strict";

const NAME_MAX = 32;
const INT_DIGITS = 12;

function tokenize(line) {
  const trimmed = line.trim();
  if (trimmed === "") {
    return [];
  }
  return trimmed.split(/[ \t]+/);
}

function parseInteger(token) {
  if (typeof token !== "string" || token.length === 0) {
    return null;
  }
  const body = token.startsWith("-") ? token.slice(1) : token;
  if (body.length === 0 || body.length > INT_DIGITS) {
    return null;
  }
  for (const ch of body) {
    if (ch < "0" || ch > "9") {
      return null;
    }
  }
  return Number.parseInt(token, 10);
}

function parseRange(token, low, high) {
  const value = parseInteger(token);
  if (value === null || value < low || value > high) {
    return null;
  }
  return value;
}

function isName(token) {
  if (typeof token !== "string" || token.length === 0 || token.length > NAME_MAX) {
    return false;
  }
  for (const ch of token) {
    const lower = ch >= "a" && ch <= "z";
    const upper = ch >= "A" && ch <= "Z";
    const digit = ch >= "0" && ch <= "9";
    if (!(lower || upper || digit || ch === "_" || ch === "-")) {
      return false;
    }
  }
  return true;
}

function hasArity(tokens, count) {
  return tokens.length - 1 === count;
}

function floorDiv(numerator, denominator) {
  const rest = numerator % denominator;
  return (numerator - rest) / denominator;
}

module.exports = { NAME_MAX, INT_DIGITS, tokenize, parseInteger, parseRange,
  isName, hasArity, floorDiv };
