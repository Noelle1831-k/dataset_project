"use strict";

const MAX_WORD = 64;
const MAX_VALUE = 1000000000;

function tokenize(line) {
  const trimmed = line.trim();
  if (trimmed.length === 0) {
    return [];
  }
  return trimmed.split(/\s+/);
}

function parseIntStrict(token) {
  if (token === undefined || token === null || token.length === 0) {
    return null;
  }
  let pos = 0;
  let sign = 1;
  if (token[0] === "+" || token[0] === "-") {
    if (token[0] === "-") {
      sign = -1;
    }
    pos = 1;
  }
  if (pos >= token.length) {
    return null;
  }
  let value = 0;
  while (pos < token.length) {
    const code = token.charCodeAt(pos);
    if (code < 48 || code > 57) {
      return null;
    }
    value = value * 10 + (code - 48);
    if (value > 1000000000000000000) {
      return null;
    }
    pos += 1;
  }
  return sign * value;
}

function validWord(token) {
  if (typeof token !== "string") {
    return false;
  }
  if (token.length < 1 || token.length > MAX_WORD) {
    return false;
  }
  for (let i = 0; i < token.length; i += 1) {
    const code = token.charCodeAt(i);
    if (code < 33 || code > 126) {
      return false;
    }
  }
  return true;
}

function bounded(token, low, high) {
  const value = parseIntStrict(token);
  if (value === null || value < low || value > high) {
    return null;
  }
  return value;
}

function lowerAscii(text) {
  let output = "";
  for (let i = 0; i < text.length; i += 1) {
    const code = text.charCodeAt(i);
    if (code >= 65 && code <= 90) {
      output += String.fromCharCode(code + 32);
    } else {
      output += text[i];
    }
  }
  return output;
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
  MAX_WORD, MAX_VALUE, tokenize, parseIntStrict,
  validWord, bounded, lowerAscii, compareIds,
};
