"use strict";
// Line tokenizer and integer argument validators.

const MAX_INT = 1000000000;

function tokenize(line) {
  const trimmed = line.trim();
  if (trimmed.length === 0) {
    return [];
  }
  const parts = [];
  let start = -1;
  for (let i = 0; i < trimmed.length; i += 1) {
    const ch = trimmed[i];
    if (ch === " " || ch === "\t" || ch === "\r") {
      if (start >= 0) {
        parts.push(trimmed.slice(start, i));
        start = -1;
      }
    } else if (start < 0) {
      start = i;
    }
  }
  if (start >= 0) {
    parts.push(trimmed.slice(start));
  }
  return parts;
}

function parseInteger(tok) {
  if (tok === undefined || tok === null) {
    return null;
  }
  const n = tok.length;
  if (n === 0) {
    return null;
  }
  let i = 0;
  let sign = 1;
  if (tok[0] === "-") {
    sign = -1;
    i = 1;
  } else if (tok[0] === "+") {
    i = 1;
  }
  if (i >= n) {
    return null;
  }
  let value = 0;
  let digits = 0;
  while (i < n) {
    const ch = tok[i];
    if (ch < "0" || ch > "9") {
      return null;
    }
    value = value * 10 + (ch.charCodeAt(0) - 48);
    if (value > MAX_INT) {
      return null;
    }
    digits += 1;
    i += 1;
  }
  if (digits === 0) {
    return null;
  }
  return sign * value;
}

function inRange(value, lo, hi) {
  if (value === null || value === undefined) {
    return false;
  }
  if (value < lo) {
    return false;
  }
  return value <= hi;
}

function parseWord(tok, maxLen) {
  if (tok === undefined || tok === null) {
    return null;
  }
  const size = tok.length;
  if (size === 0 || size > maxLen) {
    return null;
  }
  for (let i = 0; i < size; i += 1) {
    const ch = tok[i];
    if (ch < "!" || ch > "~") {
      return null;
    }
  }
  return tok;
}

function parseId(tok) {
  const value = parseInteger(tok);
  if (!inRange(value, 1, 999999)) {
    return null;
  }
  return value;
}

module.exports = { MAX_INT, tokenize, parseInteger, inRange, parseWord, parseId };
