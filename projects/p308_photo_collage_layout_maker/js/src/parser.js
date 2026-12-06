"use strict";

const ID_MAX = 12;
const INT_MAX_LEN = 6;

function tokenize(line) {
  return line.trim().split(/\s+/).filter((tok) => tok.length > 0);
}

function isAsciiLetter(ch) {
  const code = ch.charCodeAt(0);
  return (code >= 65 && code <= 90) || (code >= 97 && code <= 122);
}

function isAsciiDigit(ch) {
  const code = ch.charCodeAt(0);
  return code >= 48 && code <= 57;
}

function validId(text) {
  if (!text || text.length > ID_MAX) {
    return false;
  }
  if (!isAsciiLetter(text[0])) {
    return false;
  }
  let i = 1;
  while (i < text.length) {
    const ch = text[i];
    if (!(isAsciiLetter(ch) || isAsciiDigit(ch) || ch === "_")) {
      return false;
    }
    i += 1;
  }
  return true;
}

function toInt(text) {
  if (!text || text.length > INT_MAX_LEN) {
    return null;
  }
  let start = 0;
  if (text[0] === "-") {
    start = 1;
  }
  if (start === text.length) {
    return null;
  }
  let i = start;
  while (i < text.length) {
    if (!isAsciiDigit(text[i])) {
      return null;
    }
    i += 1;
  }
  return parseInt(text, 10);
}

function inRange(value, lo, hi) {
  return value >= lo && value <= hi;
}

function argcIs(tokens, allowed) {
  return allowed.indexOf(tokens.length) >= 0;
}

function commandOf(tokens) {
  return tokens[0].toUpperCase();
}

module.exports = {
  ID_MAX,
  tokenize,
  validId,
  toInt,
  inRange,
  argcIs,
  commandOf,
};
