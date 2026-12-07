"use strict";

function splitLine(line) {
  const trimmed = line.trim();
  if (trimmed === "") {
    return [];
  }
  return trimmed.split(/\s+/);
}

function isIdent(text) {
  if (typeof text !== "string") {
    return false;
  }
  return /^[A-Za-z0-9_]{1,12}$/.test(text);
}

function parseIntStrict(text) {
  if (typeof text !== "string" || !/^[+-]?\d{1,10}$/.test(text)) {
    return null;
  }
  const value = Number(text);
  if (value < -1000000000 || value > 1000000000) {
    return null;
  }
  return value;
}

function inRange(text, lo, hi) {
  const value = parseIntStrict(text);
  if (value === null || value < lo || value > hi) {
    return null;
  }
  return value;
}

function hasArgs(tokens, count) {
  return tokens.length === count;
}

module.exports = { splitLine, isIdent, parseIntStrict, inRange, hasArgs };
