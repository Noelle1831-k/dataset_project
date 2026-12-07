"use strict";

// Strict tokenizing and integer validation helpers.

const MAX_INT = 99999999;

function tokenize(line) {
  if (line === null || line === undefined) {
    return [];
  }
  const raw = String(line).trim();
  if (raw.length === 0) {
    return [];
  }
  const tokens = [];
  const pieces = raw.split(/\s+/);
  for (let i = 0; i < pieces.length; i += 1) {
    const clean = pieces[i].trim();
    if (clean.length > 0) {
      tokens.push(clean);
    }
  }
  return tokens;
}

function isIdent(text) {
  if (text === null || text === undefined) {
    return false;
  }
  const s = String(text);
  if (s.length < 1 || s.length > 32) {
    return false;
  }
  for (let i = 0; i < s.length; i += 1) {
    const ch = s.charAt(i);
    const isDigit = ch >= "0" && ch <= "9";
    const isUpper = ch >= "A" && ch <= "Z";
    const isLower = ch >= "a" && ch <= "z";
    if (isDigit || isUpper || isLower) {
      continue;
    }
    if (ch === "_" || ch === "-") {
      continue;
    }
    return false;
  }
  return true;
}

function parseInteger(text) {
  if (text === null || text === undefined) {
    return null;
  }
  const s = String(text);
  if (s.length === 0) {
    return null;
  }
  let sign = 1;
  let idx = 0;
  if (s.charAt(0) === "-") {
    sign = -1;
    idx = 1;
  } else if (s.charAt(0) === "+") {
    idx = 1;
  }
  if (idx >= s.length) {
    return null;
  }
  let value = 0;
  let digits = 0;
  while (idx < s.length) {
    const ch = s.charAt(idx);
    if (ch < "0" || ch > "9") {
      return null;
    }
    value = value * 10 + (ch.charCodeAt(0) - 48);
    if (value > MAX_INT) {
      return null;
    }
    digits += 1;
    idx += 1;
  }
  if (digits === 0) {
    return null;
  }
  return sign * value;
}

function parseRange(text, low, high) {
  const value = parseInteger(text);
  if (value === null) {
    return null;
  }
  if (value < low || value > high) {
    return null;
  }
  return value;
}

function parseFlag(text) {
  if (text === null || text === undefined) {
    return null;
  }
  const low = String(text).toLowerCase();
  if (low === "1" || low === "true" || low === "yes") {
    return 1;
  }
  if (low === "0" || low === "false" || low === "no") {
    return 0;
  }
  return null;
}

module.exports = { MAX_INT, tokenize, isIdent, parseInteger, parseRange, parseFlag };
