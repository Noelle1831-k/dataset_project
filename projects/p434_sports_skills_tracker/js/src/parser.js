"use strict";

const MAX_ID_LEN = 31;
const MAX_NAME_LEN = 63;
const MAX_CATEGORY_LEN = 31;
const INT_LIMIT = 1000000000000;

function isDigit(ch) {
  return ch >= "0" && ch <= "9";
}

function isAlpha(ch) {
  return (ch >= "a" && ch <= "z") || (ch >= "A" && ch <= "Z");
}

function tokenize(line) {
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

function parseInteger(token) {
  if (token === undefined || token === null || token === "") {
    return null;
  }
  let idx = 0;
  let negative = false;
  if (token[0] === "-") {
    negative = true;
    idx = 1;
  }
  if (idx >= token.length) {
    return null;
  }
  let value = 0;
  while (idx < token.length) {
    const ch = token[idx];
    if (!isDigit(ch)) {
      return null;
    }
    value = value * 10 + (ch.charCodeAt(0) - 48);
    if (value > INT_LIMIT) {
      return null;
    }
    idx += 1;
  }
  return negative ? -value : value;
}

function isIdent(token, maxLen) {
  if (token === undefined || token === null || token === "") {
    return false;
  }
  if (token.length > maxLen) {
    return false;
  }
  for (let i = 0; i < token.length; i += 1) {
    const ch = token[i];
    if (isDigit(ch) || isAlpha(ch) || ch === "_") {
      continue;
    }
    return false;
  }
  return true;
}

module.exports = {
  MAX_ID_LEN,
  MAX_NAME_LEN,
  MAX_CATEGORY_LEN,
  INT_LIMIT,
  tokenize,
  parseInteger,
  isIdent,
};
