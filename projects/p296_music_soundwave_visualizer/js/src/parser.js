"use strict";

const AMP_MIN = -10000;
const AMP_MAX = 10000;
const STYLES = ["neon", "mono", "magma", "ice"];
const MAX_DIGITS = 9;

function tokenize(line) {
  const trimmed = line.trim();
  if (trimmed.length === 0) {
    return [];
  }
  return trimmed.split(/\s+/);
}

function parseInteger(token) {
  if (token === undefined || token === null || token.length === 0) {
    return null;
  }
  let start = 0;
  if (token[0] === "+" || token[0] === "-") {
    start = 1;
  }
  if (start >= token.length || token.length - start > MAX_DIGITS) {
    return null;
  }
  for (let index = start; index < token.length; index += 1) {
    const ch = token[index];
    if (ch < "0" || ch > "9") {
      return null;
    }
  }
  return Number(token);
}

function inRange(value, low, high) {
  return value !== null && value >= low && value <= high;
}

function isDigit(ch) {
  return ch >= "0" && ch <= "9";
}

function validId(token) {
  if (token.length < 1 || token.length > 15) {
    return false;
  }
  for (const ch of token) {
    const ok =
      (ch >= "a" && ch <= "z") ||
      (ch >= "A" && ch <= "Z") ||
      isDigit(ch) ||
      ch === "_";
    if (!ok) {
      return false;
    }
  }
  return true;
}

function validTitle(token) {
  return token.length >= 1 && token.length <= 31;
}

function validStyle(token) {
  return STYLES.indexOf(token) >= 0;
}

function truncDiv(numerator, denominator) {
  if (denominator === 0) {
    return 0;
  }
  if (numerator < 0) {
    return -Math.floor(-numerator / denominator);
  }
  return Math.floor(numerator / denominator);
}

function isqrt(value) {
  if (value <= 0) {
    return 0;
  }
  let low = 0;
  let high = 1;
  while (high * high <= value) {
    high *= 2;
  }
  while (low + 1 < high) {
    const mid = Math.floor((low + high) / 2);
    if (mid * mid <= value) {
      low = mid;
    } else {
      high = mid;
    }
  }
  return low;
}

module.exports = {
  AMP_MIN,
  AMP_MAX,
  STYLES,
  tokenize,
  parseInteger,
  inRange,
  validId,
  validTitle,
  validStyle,
  truncDiv,
  isqrt,
};
