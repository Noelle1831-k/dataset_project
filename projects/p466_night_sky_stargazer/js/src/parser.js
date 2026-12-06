"use strict";

const ID_MAX = 32;
const NAME_MAX = 48;
const CONS_MAX = 24;

function tokenize(line) {
  const trimmed = line.trim();
  if (trimmed === "") {
    return [];
  }
  const parts = trimmed.split(/\s+/);
  const out = [];
  for (let i = 0; i < parts.length; i += 1) {
    if (parts[i] !== "") {
      out.push(parts[i]);
    }
  }
  return out;
}

function isNameChar(ch) {
  const code = ch.charCodeAt(0);
  if (code >= 97 && code <= 122) {
    return true;
  }
  if (code >= 65 && code <= 90) {
    return true;
  }
  if (code >= 48 && code <= 57) {
    return true;
  }
  return ch === "_" || ch === "-" || ch === ".";
}

function validToken(text, limit) {
  if (text === undefined || text === null) {
    return false;
  }
  if (text.length < 1 || text.length > limit) {
    return false;
  }
  for (let i = 0; i < text.length; i += 1) {
    if (!isNameChar(text[i])) {
      return false;
    }
  }
  return true;
}

function parseIntStrict(text) {
  if (text === undefined || text === null || text === "" || text === "-") {
    return null;
  }
  let start = 0;
  let sign = 1;
  if (text[0] === "-") {
    start = 1;
    sign = -1;
  }
  if (start >= text.length) {
    return null;
  }
  let value = 0;
  while (start < text.length) {
    const ch = text[start];
    const code = ch.charCodeAt(0);
    if (code < 48 || code > 57) {
      return null;
    }
    value = value * 10 + (code - 48);
    start += 1;
  }
  return sign * value;
}

function inRange(value, low, high) {
  if (value === null || value === undefined) {
    return false;
  }
  return value >= low && value <= high;
}

module.exports = {
  ID_MAX: ID_MAX,
  NAME_MAX: NAME_MAX,
  CONS_MAX: CONS_MAX,
  tokenize: tokenize,
  validToken: validToken,
  parseIntStrict: parseIntStrict,
  inRange: inRange,
};
