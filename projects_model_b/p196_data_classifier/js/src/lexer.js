"use strict";

const ID_MAX = 16;
const LABEL_MAX = 16;
const COORD_MIN = -100000;
const COORD_MAX = 100000;
const LETTERS = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ";
const WORD = LETTERS + "0123456789_";

function tokenize(line) {
  const trimmed = line.trim();
  return trimmed.length === 0 ? [] : trimmed.split(/\s+/);
}

function isIdentifier(text) {
  if (text.length < 1 || text.length > ID_MAX) {
    return false;
  }
  for (const ch of text) {
    if (!WORD.includes(ch)) {
      return false;
    }
  }
  return true;
}

function isLabel(text) {
  if (text.length < 1 || text.length > LABEL_MAX) {
    return false;
  }
  if (!LETTERS.includes(text[0])) {
    return false;
  }
  for (const ch of text) {
    if (!WORD.includes(ch)) {
      return false;
    }
  }
  return true;
}

function decodeInt(token, low, high) {
  if (!/^[+-]?\d+$/.test(token)) {
    return { value: 0, error: "TYPE" };
  }
  const value = Number(token);
  if (!Number.isSafeInteger(value)) {
    return { value: 0, error: "RANGE" };
  }
  if (value < low || value > high) {
    return { value: 0, error: "RANGE" };
  }
  return { value, error: null };
}

function decodeCoord(token) {
  return decodeInt(token, COORD_MIN, COORD_MAX);
}

module.exports = { tokenize, isIdentifier, isLabel, decodeInt, decodeCoord };
