"use strict";

const NAME_MIN = 1;
const NAME_MAX = 32;
const ALNUM = /^[A-Za-z0-9_-]+$/;

function tokenize(line) {
  const parts = line.split(/\s+/);
  const tokens = [];
  for (let i = 0; i < parts.length; i += 1) {
    if (parts[i].length > 0) {
      tokens.push(parts[i]);
    }
  }
  return tokens;
}

function parseInteger(text, low, high) {
  if (typeof text !== "string" || text.length === 0) {
    return null;
  }
  if (!/^[+-]?[0-9]+$/.test(text)) {
    return null;
  }
  const value = Number(text);
  if (!Number.isSafeInteger(value)) {
    return null;
  }
  if (value < low || value > high) {
    return null;
  }
  return value;
}

function isName(text) {
  if (text.length < NAME_MIN || text.length > NAME_MAX) {
    return false;
  }
  return ALNUM.test(text);
}

function datePartsOk(value) {
  const month = Math.floor(value / 100) % 100;
  const day = value % 100;
  if (month < 1 || month > 12) {
    return false;
  }
  if (day < 1 || day > 31) {
    return false;
  }
  return true;
}

function arity(tokens, want) {
  return tokens.length === want;
}

function compareIds(left, right) {
  if (left < right) {
    return -1;
  }
  if (left > right) {
    return 1;
  }
  return 0;
}

module.exports = {
  tokenize,
  parseInteger,
  isName,
  datePartsOk,
  arity,
  compareIds,
};
