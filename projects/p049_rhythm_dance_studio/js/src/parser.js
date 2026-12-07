"use strict";
// Protocol tokenizer and strict scalar validation.
const INT_RE = /^-?\d+$/;
const ID_RE = /^[A-Za-z0-9_]+$/;

function tokenize(line) {
  const parts = line.trim().split(/\s+/);
  if (parts.length === 1 && parts[0] === "") {
    return [];
  }
  return parts;
}

function parseInteger(token, low, high) {
  if (typeof token !== "string" || !INT_RE.test(token)) {
    return null;
  }
  const value = Number.parseInt(token, 10);
  if (!Number.isSafeInteger(value) || value < low || value > high) {
    return null;
  }
  return value;
}

function validId(token) {
  if (typeof token !== "string" || token.length < 1 || token.length > 15) {
    return false;
  }
  return ID_RE.test(token);
}

function validText(token, limit) {
  if (typeof token !== "string" || token.length < 1 || token.length > limit) {
    return false;
  }
  return !/\s/.test(token);
}

function clamp(value, low, high) {
  if (value < low) {
    return low;
  }
  if (value > high) {
    return high;
  }
  return value;
}

module.exports = { tokenize, parseInteger, validId, validText, clamp };
