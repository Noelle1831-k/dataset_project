"use strict";

const MAX_WORD = 24;
const MAX_SPORT = 16;

function tokenize(line) {
  const text = line.trim();
  if (text.length === 0) {
    return [];
  }
  const parts = text.split(/\s+/);
  return parts;
}

function isWord(text, maxLen) {
  if (typeof text !== "string" || text.length < 1 || text.length > maxLen) {
    return false;
  }
  const first = text.charCodeAt(0);
  const upper = first >= 65 && first <= 90;
  const lower = first >= 97 && first <= 122;
  if (!upper && !lower) {
    return false;
  }
  let idx = 1;
  while (idx < text.length) {
    const code = text.charCodeAt(idx);
    const letter = (code >= 65 && code <= 90) || (code >= 97 && code <= 122);
    const digit = code >= 48 && code <= 57;
    const mark = code === 95 || code === 45;
    if (!letter && !digit && !mark) {
      return false;
    }
    idx += 1;
  }
  return true;
}

function parseInteger(text) {
  if (typeof text !== "string" || text.length === 0) {
    return null;
  }
  let idx = 0;
  let sign = 1;
  if (text[0] === "-") {
    sign = -1;
    idx = 1;
  }
  if (idx >= text.length) {
    return null;
  }
  let value = 0;
  while (idx < text.length) {
    const code = text.charCodeAt(idx);
    if (code < 48 || code > 57) {
      return null;
    }
    value = value * 10 + (code - 48);
    if (value > 1000000000000) {
      return null;
    }
    idx += 1;
  }
  return sign * value;
}

function parseBounded(text, low, high) {
  const value = parseInteger(text);
  if (value === null) {
    return null;
  }
  if (value < low || value > high) {
    return null;
  }
  return value;
}

function parseId(text) {
  const value = parseInteger(text);
  if (value === null || value < 1 || value > 1000000000) {
    return null;
  }
  return value;
}

function commandOf(tokens) {
  if (tokens.length === 0) {
    return "";
  }
  return tokens[0].toUpperCase();
}

module.exports = {
  MAX_WORD,
  MAX_SPORT,
  tokenize,
  isWord,
  parseInteger,
  parseBounded,
  parseId,
  commandOf,
};
