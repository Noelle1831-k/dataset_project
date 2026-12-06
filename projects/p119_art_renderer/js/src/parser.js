"use strict";

const ID_MAX_LEN = 24;
const INT_MAX_DIGITS = 9;

function tokenize(line) {
  const stripped = line.trim();
  if (stripped.length === 0) {
    return [];
  }
  return stripped.split(/\s+/);
}

function isAsciiAlnum(ch) {
  if (ch >= "0" && ch <= "9") {
    return true;
  }
  if (ch >= "a" && ch <= "z") {
    return true;
  }
  return ch >= "A" && ch <= "Z";
}

function isValidId(tok) {
  if (typeof tok !== "string") {
    return false;
  }
  if (tok.length === 0 || tok.length > ID_MAX_LEN) {
    return false;
  }
  if (!isAsciiAlnum(tok.charAt(0))) {
    return false;
  }
  for (const ch of tok) {
    if (isAsciiAlnum(ch)) {
      continue;
    }
    if (ch === "_" || ch === "-") {
      continue;
    }
    return false;
  }
  return true;
}

function parseIntStrict(tok) {
  if (typeof tok !== "string" || tok.length === 0) {
    return null;
  }
  const negative = tok.charAt(0) === "-";
  const body = negative ? tok.slice(1) : tok;
  if (body.length === 0 || body.length > INT_MAX_DIGITS) {
    return null;
  }
  let value = 0;
  for (let i = 0; i < body.length; i += 1) {
    const ch = body.charAt(i);
    if (ch < "0" || ch > "9") {
      return null;
    }
    value = value * 10 + (ch.charCodeAt(0) - 48);
  }
  return negative ? -value : value;
}

function parseInRange(tok, low, high) {
  const value = parseIntStrict(tok);
  if (value === null) {
    return { code: "SYNTAX", value: null };
  }
  if (value < low || value > high) {
    return { code: "RANGE", value: null };
  }
  return { code: null, value };
}

function matchEnum(tok, allowed) {
  if (typeof tok !== "string") {
    return null;
  }
  const upper = tok.toUpperCase();
  for (const name of allowed) {
    if (upper === name) {
      return name;
    }
  }
  return null;
}

function truncDiv(numerator, denominator) {
  if (denominator === 0) {
    return 0;
  }
  return Math.trunc(numerator / denominator);
}

function clamp(value, low, high) {
  if (value < low) {
    return low;
  }
  if (value > high) {
    return high;
  }
  return value;
}

module.exports = {
  tokenize,
  isAsciiAlnum,
  isValidId,
  parseIntStrict,
  parseInRange,
  matchEnum,
  truncDiv,
  clamp,
};
