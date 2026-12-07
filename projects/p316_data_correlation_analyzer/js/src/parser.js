"use strict";

const NAME_LIMIT = 16;
const IDX_LIMIT = 1000;
const VAL_LIMIT = 500;
const SAMPLE_CAP = 50;
const HISTORY_CAP = 32;

function tokenize(line) {
  const stripped = line.trim();
  if (stripped.length === 0) {
    return [];
  }
  return stripped.split(/\s+/);
}

function normalizeCommand(token) {
  return token.toUpperCase();
}

function isAlpha(ch) {
  return (ch >= "a" && ch <= "z") || (ch >= "A" && ch <= "Z");
}

function isDigit(ch) {
  return ch >= "0" && ch <= "9";
}

function isName(text) {
  if (text.length === 0 || text.length > NAME_LIMIT) {
    return false;
  }
  const first = text[0];
  if (!isAlpha(first) && first !== "_") {
    return false;
  }
  for (let i = 0; i < text.length; i += 1) {
    const ch = text[i];
    if (!isAlpha(ch) && !isDigit(ch) && ch !== "_") {
      return false;
    }
  }
  return true;
}

function scanInteger(text, limit) {
  if (text.length === 0 || text.length > 8) {
    return null;
  }
  let pos = 0;
  let negative = false;
  if (text[0] === "-" || text[0] === "+") {
    negative = text[0] === "-";
    pos = 1;
  }
  if (pos === text.length) {
    return null;
  }
  let value = 0;
  while (pos < text.length) {
    const ch = text[pos];
    if (!isDigit(ch)) {
      return null;
    }
    value = value * 10 + (ch.charCodeAt(0) - 48);
    if (value > limit) {
      return null;
    }
    pos += 1;
  }
  return negative ? -value : value;
}

function parseIndex(text) {
  const value = scanInteger(text, IDX_LIMIT - 1);
  if (value === null || value < 0) {
    return null;
  }
  return value;
}

function parseValue(text) {
  return scanInteger(text, VAL_LIMIT);
}

function parsePositive(text, maximum) {
  const value = scanInteger(text, maximum);
  if (value === null || value <= 0) {
    return null;
  }
  return value;
}

module.exports = {
  NAME_LIMIT,
  IDX_LIMIT,
  VAL_LIMIT,
  SAMPLE_CAP,
  HISTORY_CAP,
  tokenize,
  normalizeCommand,
  isName,
  scanInteger,
  parseIndex,
  parseValue,
  parsePositive,
};
