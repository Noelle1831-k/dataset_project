"use strict";

const ID_LEN = 24;
const WORD_LEN = 32;

function tokenize(line) {
  const parts = line.split(/\s+/);
  return parts.filter((part) => part.length > 0);
}

function isDigit(ch) {
  return ch >= "0" && ch <= "9";
}

function isAlpha(ch) {
  return (ch >= "a" && ch <= "z") || (ch >= "A" && ch <= "Z");
}

function isAlnum(ch) {
  return isDigit(ch) || isAlpha(ch);
}

function parseInteger(text) {
  if (!text) {
    return null;
  }
  let index = 0;
  let sign = 1;
  if (text[0] === "-") {
    sign = -1;
    index = 1;
  }
  if (index >= text.length) {
    return null;
  }
  let value = 0;
  while (index < text.length) {
    const ch = text[index];
    if (!isDigit(ch)) {
      return null;
    }
    value = value * 10 + (ch.charCodeAt(0) - 48);
    if (value > 2000000000) {
      return null;
    }
    index += 1;
  }
  return sign * value;
}

function validId(text) {
  if (!text || text.length > ID_LEN) {
    return false;
  }
  for (let i = 0; i < text.length; i += 1) {
    const ch = text[i];
    if (!isAlnum(ch) && ch !== "_" && ch !== "-") {
      return false;
    }
  }
  return true;
}

function validWord(text) {
  if (!text || text.length > WORD_LEN) {
    return false;
  }
  for (let i = 0; i < text.length; i += 1) {
    const code = text.charCodeAt(i);
    if (code < 33 || code > 126) {
      return false;
    }
  }
  return true;
}

function intIn(text, low, high) {
  const value = parseInteger(text);
  if (value === null || value < low || value > high) {
    return null;
  }
  return value;
}

module.exports = {
  tokenize,
  parseInteger,
  validId,
  validWord,
  intIn,
};
