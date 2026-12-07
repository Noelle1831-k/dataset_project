"use strict";

const KINDS = ["INF", "ARM", "AIR", "SEA"];
const STATUS = ["ACTIVE", "RESERVE", "RETIRED"];

function tokenize(line) {
  return line.trim().split(/\s+/).filter((part) => part.length > 0);
}

function isAlphaNum(text) {
  if (!text) {
    return false;
  }
  for (let i = 0; i < text.length; i += 1) {
    const code = text.charCodeAt(i);
    const digit = code >= 48 && code <= 57;
    const upper = code >= 65 && code <= 90;
    const lower = code >= 97 && code <= 122;
    if (!digit && !upper && !lower) {
      return false;
    }
  }
  return true;
}

function parseInteger(text) {
  if (!text) {
    return null;
  }
  let start = 0;
  if (text[0] === "-") {
    start = 1;
    if (text.length === 1) {
      return null;
    }
  }
  for (let i = start; i < text.length; i += 1) {
    const code = text.charCodeAt(i);
    if (code < 48 || code > 57) {
      return null;
    }
  }
  const value = parseInt(text, 10);
  if (!Number.isFinite(value)) {
    return null;
  }
  return value;
}

function parseWord(text, limit) {
  if (!isAlphaNum(text)) {
    return null;
  }
  if (text.length > limit) {
    return null;
  }
  return text;
}

function inRange(value, low, high) {
  if (value === null || value === undefined) {
    return false;
  }
  return value >= low && value <= high;
}

function kindOk(kind) {
  return KINDS.indexOf(kind) >= 0;
}

function statusOk(status) {
  return STATUS.indexOf(status) >= 0;
}

function commandAndArgs(line) {
  const parts = tokenize(line);
  if (parts.length === 0) {
    return [null, []];
  }
  return [parts[0].toUpperCase(), parts.slice(1)];
}

module.exports = {
  KINDS,
  STATUS,
  tokenize,
  isAlphaNum,
  parseInteger,
  parseWord,
  inRange,
  kindOk,
  statusOk,
  commandAndArgs,
};
