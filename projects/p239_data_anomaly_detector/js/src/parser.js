"use strict";

const ID_MIN_LEN = 1;
const ID_MAX_LEN = 16;
const VALUE_MIN = -100000;
const VALUE_MAX = 100000;

function tokenize(line) {
  const trimmed = line.trim();
  if (!trimmed) {
    return [];
  }
  return trimmed.split(/\s+/);
}

function isDigit(ch) {
  return ch >= "0" && ch <= "9";
}

function isAlphaNum(ch) {
  if (isDigit(ch)) {
    return true;
  }
  return (ch >= "a" && ch <= "z") || (ch >= "A" && ch <= "Z");
}

function isValidId(token) {
  if (!token || token.length < ID_MIN_LEN || token.length > ID_MAX_LEN) {
    return false;
  }
  for (let i = 0; i < token.length; i += 1) {
    const ch = token[i];
    if (isAlphaNum(ch) || ch === "_" || ch === "-") {
      continue;
    }
    return false;
  }
  return true;
}

function parseInteger(token) {
  if (!token) {
    return null;
  }
  let body = token;
  if (body[0] === "+" || body[0] === "-") {
    body = body.slice(1);
  }
  if (!body) {
    return null;
  }
  for (let i = 0; i < body.length; i += 1) {
    if (!isDigit(body[i])) {
      return null;
    }
  }
  const value = Number(token);
  if (!Number.isInteger(value)) {
    return null;
  }
  return value;
}

function parseValue(token) {
  const value = parseInteger(token);
  if (value === null) {
    return null;
  }
  if (value < VALUE_MIN || value > VALUE_MAX) {
    return null;
  }
  return value;
}

function parseBounded(token, low, high) {
  const value = parseInteger(token);
  if (value === null) {
    return null;
  }
  if (value < low || value > high) {
    return null;
  }
  return value;
}

function parseId(token) {
  return isValidId(token) ? token : null;
}

module.exports = {
  ID_MIN_LEN,
  ID_MAX_LEN,
  VALUE_MIN,
  VALUE_MAX,
  tokenize,
  isDigit,
  isAlphaNum,
  isValidId,
  parseInteger,
  parseValue,
  parseBounded,
  parseId,
};
