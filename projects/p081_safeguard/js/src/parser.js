"use strict";

function tokenize(line) {
  const trimmed = line.trim();
  if (trimmed.length === 0) {
    return [];
  }
  return trimmed.split(/\s+/);
}

function isDigit(ch) {
  return ch >= "0" && ch <= "9";
}

function isAlpha(ch) {
  return (ch >= "A" && ch <= "Z") || (ch >= "a" && ch <= "z");
}

function isId(value) {
  if (value.length < 1 || value.length > 16) {
    return false;
  }
  if (!isDigit(value[0]) && !isAlpha(value[0])) {
    return false;
  }
  for (let i = 1; i < value.length; i += 1) {
    const ch = value[i];
    if (isDigit(ch) || isAlpha(ch) || ch === "_" || ch === "-") {
      continue;
    }
    return false;
  }
  return true;
}

function parseInteger(text, allowNegative) {
  if (!text) {
    return null;
  }
  let start = 0;
  if (text[0] === "-") {
    if (!allowNegative) {
      return null;
    }
    start = 1;
  }
  if (start >= text.length) {
    return null;
  }
  for (let i = start; i < text.length; i += 1) {
    if (!isDigit(text[i])) {
      return null;
    }
  }
  return parseInt(text, 10);
}

function parseRanged(text, low, high, allowNegative) {
  const value = parseInteger(text, allowNegative === true);
  if (value === null || value < low || value > high) {
    return null;
  }
  return value;
}

module.exports = { tokenize, isId, parseInteger, parseRanged };
