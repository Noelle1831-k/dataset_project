"use strict";

const MAX_MAGNITUDE = 9000000000000000;
const MAX_ID_LEN = 24;
const CATEGORIES = ["other", "product", "service", "subscription"];

function tokenize(line) {
  const parts = line.split(/\s+/);
  const tokens = [];
  for (const part of parts) {
    if (part.length > 0) {
      tokens.push(part);
    }
  }
  return tokens;
}

function isDigit(ch) {
  return ch >= "0" && ch <= "9";
}

function isIdChar(ch) {
  if (ch >= "a" && ch <= "z") {
    return true;
  }
  if (ch >= "A" && ch <= "Z") {
    return true;
  }
  if (isDigit(ch)) {
    return true;
  }
  return ch === "_";
}

function validId(text) {
  if (text === undefined || text.length === 0 || text.length > MAX_ID_LEN) {
    return false;
  }
  for (let i = 0; i < text.length; i += 1) {
    if (!isIdChar(text[i])) {
      return false;
    }
  }
  return true;
}

function parseIntStrict(text) {
  if (text === undefined || text.length === 0) {
    return null;
  }
  let body = text;
  if (text[0] === "+" || text[0] === "-") {
    body = text.slice(1);
  }
  if (body.length === 0 || body.length > 16) {
    return null;
  }
  for (let i = 0; i < body.length; i += 1) {
    if (!isDigit(body[i])) {
      return null;
    }
  }
  const value = parseInt(text, 10);
  if (value > MAX_MAGNITUDE || value < -MAX_MAGNITUDE) {
    return null;
  }
  return value;
}

function parseNonNegative(text) {
  const value = parseIntStrict(text);
  if (value === null || value < 0) {
    return null;
  }
  return value;
}

function parsePositive(text) {
  const value = parseIntStrict(text);
  if (value === null || value <= 0) {
    return null;
  }
  return value;
}

function validCategory(text) {
  return CATEGORIES.indexOf(text) >= 0;
}

function commandOf(tokens) {
  if (tokens.length === 0) {
    return "";
  }
  return tokens[0].toUpperCase();
}

module.exports = {
  MAX_MAGNITUDE,
  MAX_ID_LEN,
  CATEGORIES,
  tokenize,
  isDigit,
  isIdChar,
  validId,
  parseIntStrict,
  parseNonNegative,
  parsePositive,
  validCategory,
  commandOf,
};
