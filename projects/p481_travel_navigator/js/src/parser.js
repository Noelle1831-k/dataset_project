"use strict";

const CATEGORIES = ["city", "landmark", "food", "park", "transit", "hotel"];
const MODES = ["walk", "bus", "train", "ferry"];
const MAX_ID = 1000000;
const MAX_MINUTES = 100000;
const MAX_PHONE = 999999999;

function splitLine(line) {
  const text = line.trim();
  if (text.length === 0) {
    return [];
  }
  return text.split(/\s+/);
}

function parseInteger(token, lo, hi) {
  if (token === undefined || token === null) {
    return null;
  }
  if (token.length === 0 || token.length > 12) {
    return null;
  }
  let body = token;
  let sign = 1;
  if (body[0] === "-" || body[0] === "+") {
    if (body[0] === "-") {
      sign = -1;
    }
    body = body.slice(1);
  }
  if (body.length === 0) {
    return null;
  }
  let value = 0;
  for (let i = 0; i < body.length; i += 1) {
    const ch = body[i];
    if (ch < "0" || ch > "9") {
      return null;
    }
    value = value * 10 + (ch.charCodeAt(0) - 48);
  }
  value = sign * value;
  if (value < lo || value > hi) {
    return null;
  }
  return value;
}

function parseId(token) {
  return parseInteger(token, 1, MAX_ID);
}

function parseWord(token) {
  if (token === undefined || token === null) {
    return null;
  }
  if (token.length === 0 || token.length > 16) {
    return null;
  }
  for (let i = 0; i < token.length; i += 1) {
    const ch = token[i];
    if (ch === " " || ch === "\t") {
      return null;
    }
  }
  return token;
}

function parseCategory(token) {
  return CATEGORIES.indexOf(token) >= 0 ? token : null;
}

function parseMode(token) {
  return MODES.indexOf(token) >= 0 ? token : null;
}

function parseFlag(token) {
  if (token === "1") {
    return 1;
  }
  if (token === "0") {
    return 0;
  }
  return null;
}

function parsePhone(token) {
  return parseInteger(token, 0, MAX_PHONE);
}

module.exports = {
  CATEGORIES,
  MODES,
  MAX_ID,
  MAX_MINUTES,
  MAX_PHONE,
  splitLine,
  parseInteger,
  parseId,
  parseWord,
  parseCategory,
  parseMode,
  parseFlag,
  parsePhone,
};
