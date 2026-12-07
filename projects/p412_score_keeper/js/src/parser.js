"use strict";

const MAX_INT_DIGITS = 12;
const MAX_NAME_LEN = 16;
const MIN_NAME_LEN = 1;

function tokenize(line) {
  const trimmed = line.split("\n").join(" ").split("\r").join(" ");
  return trimmed.split(/\s+/).filter((token) => token.length > 0);
}

function isDigit(ch) {
  return ch >= "0" && ch <= "9";
}

function isNameChar(ch) {
  if (ch >= "a" && ch <= "z") {
    return true;
  }
  if (ch >= "A" && ch <= "Z") {
    return true;
  }
  return isDigit(ch) || ch === "_";
}

function parseInteger(text) {
  if (text === undefined || text === null || text.length === 0) {
    return null;
  }
  let start = 0;
  if (text[0] === "+" || text[0] === "-") {
    start = 1;
  }
  if (start >= text.length) {
    return null;
  }
  let digits = 0;
  for (let index = start; index < text.length; index += 1) {
    if (!isDigit(text[index])) {
      return null;
    }
    digits += 1;
  }
  if (digits > MAX_INT_DIGITS) {
    return null;
  }
  const magnitude = parseInt(text.slice(start), 10);
  const sign = text[0] === "-" ? -1 : 1;
  return sign * magnitude;
}

function parseBounded(text, low, high) {
  const value = parseInteger(text);
  if (value === null || value < low || value > high) {
    return null;
  }
  return value;
}

function validName(text) {
  if (text === undefined || text === null) {
    return false;
  }
  if (text.length < MIN_NAME_LEN || text.length > MAX_NAME_LEN) {
    return false;
  }
  for (const ch of text) {
    if (!isNameChar(ch)) {
      return false;
    }
  }
  return true;
}

function sameName(left, right) {
  return left.toUpperCase() === right.toUpperCase();
}

module.exports = {
  tokenize,
  parseInteger,
  parseBounded,
  validName,
  sameName,
  isDigit,
  isNameChar,
};
