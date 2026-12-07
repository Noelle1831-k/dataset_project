"use strict";

function isDigit(ch) {
  return ch >= "0" && ch <= "9";
}

function isAlphaNum(ch) {
  if (ch >= "a" && ch <= "z") {
    return true;
  }
  if (ch >= "A" && ch <= "Z") {
    return true;
  }
  return isDigit(ch);
}

function tokenize(line) {
  const stripped = line.trim();
  if (stripped.length === 0) {
    return [];
  }
  return stripped.split(/\s+/);
}

function parseInteger(token) {
  if (!token || token.length === 0) {
    return null;
  }
  let start = 0;
  if (token[0] === "+" || token[0] === "-") {
    start = 1;
  }
  if (start === token.length) {
    return null;
  }
  for (let index = start; index < token.length; index += 1) {
    if (!isDigit(token[index])) {
      return null;
    }
  }
  const value = Number(token);
  if (!Number.isSafeInteger(value)) {
    return null;
  }
  return value;
}

function checkRange(value, low, high) {
  if (value === null) {
    return "NUM";
  }
  if (value < low || value > high) {
    return "RANGE";
  }
  return null;
}

function validId(token) {
  if (!token || token.length > 31) {
    return false;
  }
  for (let index = 0; index < token.length; index += 1) {
    const ch = token[index];
    if (!isAlphaNum(ch) && ch !== "_" && ch !== "-") {
      return false;
    }
  }
  return true;
}

function validWord(token) {
  if (!token || token.length > 31) {
    return false;
  }
  for (let index = 0; index < token.length; index += 1) {
    const ch = token[index];
    if (!isAlphaNum(ch) && ch !== "_" && ch !== "-" && ch !== ".") {
      return false;
    }
  }
  return true;
}

function validTitle(token) {
  if (!token || token.length > 64) {
    return false;
  }
  for (let index = 0; index < token.length; index += 1) {
    const code = token.charCodeAt(index);
    if (code < 33 || code > 126) {
      return false;
    }
  }
  return true;
}

function parseScope(token) {
  if (token === "OPEN" || token === "CLOSED" || token === "ALL") {
    return token;
  }
  return null;
}

module.exports = {
  tokenize,
  parseInteger,
  checkRange,
  validId,
  validWord,
  validTitle,
  parseScope,
};
