"use strict";

const MAX_TEXT = 60;
const MAX_NAME = 16;
const MAX_DURATION = 7200000;
const MIN_SIZE = 8;
const MAX_SIZE = 96;
const INT_LIMIT = 1000000000;

function tokens(line) {
  return line.trim().split(/\s+/);
}

function splitHead(line, count) {
  const text = line.trim();
  const parts = [];
  let index = 0;
  while (parts.length < count - 1) {
    while (index < text.length && /\s/.test(text[index])) {
      index += 1;
    }
    if (index >= text.length) {
      return null;
    }
    const start = index;
    while (index < text.length && !/\s/.test(text[index])) {
      index += 1;
    }
    parts.push(text.slice(start, index));
  }
  while (index < text.length && /\s/.test(text[index])) {
    index += 1;
  }
  if (index >= text.length) {
    return null;
  }
  parts.push(text.slice(index));
  return parts;
}

function parseIntStrict(token) {
  if (!token || !/^[+-]?\d+$/.test(token)) {
    return null;
  }
  const value = Number(token);
  if (!Number.isSafeInteger(value)) {
    return null;
  }
  if (value < -INT_LIMIT || value > INT_LIMIT) {
    return null;
  }
  return value;
}

function parseName(token) {
  if (!token || token.length > MAX_NAME) {
    return null;
  }
  if (!/^[A-Za-z0-9_]+$/.test(token)) {
    return null;
  }
  return token;
}

function parseStyleToken(token) {
  if (!token || token.length > MAX_NAME) {
    return null;
  }
  if (!/^[A-Za-z0-9_-]+$/.test(token)) {
    return null;
  }
  return token;
}

function parseRange(startTok, endTok, limit) {
  const start = parseIntStrict(startTok);
  const end = parseIntStrict(endTok);
  if (start === null || end === null) {
    return null;
  }
  if (start < 0 || end <= start || end > limit) {
    return null;
  }
  return [start, end];
}

function parseDuration(token) {
  const value = parseIntStrict(token);
  if (value === null || value <= 0 || value > MAX_DURATION) {
    return null;
  }
  return value;
}

function cleanText(raw) {
  const text = raw.split(/\s+/).filter((word) => word.length > 0).join(" ");
  if (!text || text.length > MAX_TEXT) {
    return null;
  }
  return text;
}

function isBlank(line) {
  return line.trim().length === 0;
}

module.exports = {
  MAX_TEXT, MAX_NAME, MAX_DURATION, MIN_SIZE, MAX_SIZE, INT_LIMIT,
  tokens, splitHead, parseIntStrict, parseName, parseStyleToken,
  parseRange, parseDuration, cleanText, isBlank
};
