"use strict";

const NAME_MAX = 16;
const TYPES = ["castle", "farm", "market", "mine", "barracks"];

function tokenize(line) {
  const trimmed = line.trim();
  if (trimmed.length === 0) {
    return [];
  }
  return trimmed.split(/\s+/);
}

function isDigits(text) {
  if (text.length === 0) {
    return false;
  }
  for (let i = 0; i < text.length; i += 1) {
    const code = text.charCodeAt(i);
    if (code < 48 || code > 57) {
      return false;
    }
  }
  return true;
}

function parsePositive(token) {
  if (token === undefined || token === null || !isDigits(token)) {
    return null;
  }
  const value = Number(token);
  if (value > 1000000000) {
    return null;
  }
  return value;
}

function isName(token) {
  if (token === undefined || token.length === 0 || token.length > NAME_MAX) {
    return false;
  }
  for (let i = 0; i < token.length; i += 1) {
    const ch = token.charAt(i);
    const lower = ch >= "a" && ch <= "z";
    const digit = ch >= "0" && ch <= "9";
    if (!lower && !digit && ch !== "_") {
      return false;
    }
  }
  return true;
}

function isType(token) {
  return TYPES.indexOf(token) >= 0;
}

function typeIndex(token) {
  for (let i = 0; i < TYPES.length; i += 1) {
    if (TYPES[i] === token) {
      return i;
    }
  }
  return -1;
}

function clampNonneg(value) {
  return value > 0 ? value : 0;
}

module.exports = {
  NAME_MAX,
  TYPES,
  tokenize,
  isDigits,
  parsePositive,
  isName,
  isType,
  typeIndex,
  clampNonneg,
};
