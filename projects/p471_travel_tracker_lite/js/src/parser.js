"use strict";

// Tokenizer and strict scalar scanners for the travel line protocol.

const ID_MAX = 16;
const DEST_MAX = 16;
const ACT_MAX = 12;
const MAX_ACTS = 8;
const INT_LIMIT = 1000000000;

function tokenize(line) {
  const trimmed = line.trim();
  if (trimmed.length === 0) {
    return [];
  }
  return trimmed.split(/\s+/);
}

function isAlnum(ch) {
  if (ch >= "a" && ch <= "z") {
    return true;
  }
  if (ch >= "A" && ch <= "Z") {
    return true;
  }
  if (ch >= "0" && ch <= "9") {
    return true;
  }
  return ch === "_";
}

function validToken(text, limit) {
  if (text.length < 1 || text.length > limit) {
    return false;
  }
  let i = 0;
  while (i < text.length) {
    if (!isAlnum(text.charAt(i))) {
      return false;
    }
    i += 1;
  }
  return true;
}

function parseIntStrict(text) {
  if (text.length === 0) {
    return null;
  }
  let pos = 0;
  let sign = 1;
  const head = text.charAt(0);
  if (head === "-") {
    sign = -1;
    pos = 1;
  } else if (head === "+") {
    pos = 1;
  }
  if (pos >= text.length) {
    return null;
  }
  let value = 0;
  while (pos < text.length) {
    const code = text.charCodeAt(pos);
    if (code < 48 || code > 57) {
      return null;
    }
    value = value * 10 + (code - 48);
    if (value > INT_LIMIT) {
      return null;
    }
    pos += 1;
  }
  return sign * value;
}

function parseBounded(text, low, high) {
  const value = parseIntStrict(text);
  if (value === null) {
    return null;
  }
  if (value < low || value > high) {
    return null;
  }
  return value;
}

function parseActivityList(text) {
  if (text === "-") {
    return [];
  }
  const parts = text.split(",");
  if (parts.length > MAX_ACTS) {
    return null;
  }
  const acts = [];
  const seen = new Set();
  for (let i = 0; i < parts.length; i += 1) {
    const part = parts[i];
    if (!validToken(part, ACT_MAX)) {
      return null;
    }
    if (seen.has(part)) {
      return null;
    }
    seen.add(part);
    acts.push(part);
  }
  return acts;
}

function splitHead(line) {
  const tokens = tokenize(line);
  if (tokens.length === 0) {
    return { verb: null, args: [] };
  }
  return { verb: tokens[0], args: tokens.slice(1) };
}

module.exports = {
  ID_MAX, DEST_MAX, ACT_MAX, MAX_ACTS, INT_LIMIT,
  tokenize, validToken, parseIntStrict, parseBounded, parseActivityList, splitHead,
};
