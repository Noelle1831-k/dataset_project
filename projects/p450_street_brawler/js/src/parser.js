"use strict";

const MAX_ID_LEN = 16;
const MAX_NAME_LEN = 16;

function tokenizeLine(line) {
  const tokens = [];
  let current = "";
  for (let i = 0; i < line.length; i += 1) {
    const ch = line[i];
    if (ch === " " || ch === "\t" || ch === "\r" || ch === "\n") {
      if (current !== "") {
        tokens.push(current);
        current = "";
      }
    } else {
      current += ch;
    }
  }
  if (current !== "") {
    tokens.push(current);
  }
  return tokens;
}

function parseIntStrict(text) {
  if (text === undefined || text === null || text === "") {
    return null;
  }
  let start = 0;
  if (text[0] === "-") {
    start = 1;
    if (text.length === 1) {
      return null;
    }
  }
  for (let i = start; i < text.length; i += 1) {
    if (text[i] < "0" || text[i] > "9") {
      return null;
    }
  }
  return Number(text);
}

function parseRanged(text, low, high) {
  const value = parseIntStrict(text);
  if (value === null || value < low || value > high) {
    return null;
  }
  return value;
}

function isIdentifier(text) {
  if (text === undefined || text === null || text.length < 1 || text.length > MAX_ID_LEN) {
    return false;
  }
  for (let i = 0; i < text.length; i += 1) {
    const ch = text[i];
    const lower = ch >= "a" && ch <= "z";
    const digit = ch >= "0" && ch <= "9";
    if (lower || digit || ch === "_") {
      continue;
    }
    return false;
  }
  return true;
}

function isName(text) {
  if (!isIdentifier(text) || text.length > MAX_NAME_LEN) {
    return false;
  }
  if (text[0] >= "0" && text[0] <= "9") {
    return false;
  }
  return true;
}

function expectTokens(tokens, minimum, maximum) {
  return tokens.length >= minimum && tokens.length <= maximum;
}

module.exports = {
  MAX_ID_LEN,
  MAX_NAME_LEN,
  tokenizeLine,
  parseIntStrict,
  parseRanged,
  isIdentifier,
  isName,
  expectTokens,
};
