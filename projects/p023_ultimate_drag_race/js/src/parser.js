"use strict";

const MAX_ID_LEN = 15;

function splitTokens(line) {
  const parts = line.split(/\s+/);
  const out = [];
  for (let i = 0; i < parts.length; i += 1) {
    if (parts[i].length > 0) {
      out.push(parts[i]);
    }
  }
  return out;
}

function isIntToken(tok) {
  if (!tok) {
    return false;
  }
  let start = 0;
  if (tok[0] === "+" || tok[0] === "-") {
    start = 1;
  }
  if (start >= tok.length) {
    return false;
  }
  for (let i = start; i < tok.length; i += 1) {
    const ch = tok[i];
    if (ch < "0" || ch > "9") {
      return false;
    }
  }
  return true;
}

function parseIntToken(tok) {
  if (!isIntToken(tok)) {
    return null;
  }
  const sign = tok[0] === "-" ? -1 : 1;
  const digits = tok[0] === "+" || tok[0] === "-" ? tok.slice(1) : tok;
  let value = 0;
  for (let i = 0; i < digits.length; i += 1) {
    value = value * 10 + (digits.charCodeAt(i) - 48);
  }
  return sign * value;
}

function parseRange(tok, lo, hi) {
  const value = parseIntToken(tok);
  if (value === null) {
    return null;
  }
  if (value < lo || value > hi) {
    return null;
  }
  return value;
}

function isAlphaNum(ch) {
  if (ch >= "a" && ch <= "z") {
    return true;
  }
  if (ch >= "A" && ch <= "Z") {
    return true;
  }
  if (ch >= "0" && ch <= "9") {
    return true;
  }
  return false;
}

function isValidId(tok) {
  if (!tok || tok.length > MAX_ID_LEN) {
    return false;
  }
  for (let i = 0; i < tok.length; i += 1) {
    const ch = tok[i];
    if (isAlphaNum(ch)) {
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
  MAX_ID_LEN,
  splitTokens,
  isIntToken,
  parseIntToken,
  parseRange,
  isValidId,
};
