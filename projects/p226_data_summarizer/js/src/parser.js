"use strict";

const MAX_IDENT = 24;
const MAX_VALUE = 1000000000;
const MIN_VALUE = -1000000000;

function tokenize(line) {
  const trimmed = line.trim();
  if (trimmed.length === 0) {
    return [];
  }
  const parts = trimmed.split(/\s+/);
  const tokens = [];
  for (let i = 0; i < parts.length; i += 1) {
    if (parts[i].length > 0) {
      tokens.push(parts[i]);
    }
  }
  return tokens;
}

function isAlphaChar(ch) {
  return (ch >= "A" && ch <= "Z") || (ch >= "a" && ch <= "z");
}

function isDigitChar(ch) {
  return ch >= "0" && ch <= "9";
}

function isIdent(token) {
  if (token === undefined || token === null) {
    return false;
  }
  if (token.length === 0 || token.length > MAX_IDENT) {
    return false;
  }
  const head = token[0];
  if (!(isAlphaChar(head) || head === "_")) {
    return false;
  }
  let index = 1;
  while (index < token.length) {
    const ch = token[index];
    if (!(isAlphaChar(ch) || isDigitChar(ch) || ch === "_")) {
      return false;
    }
    index += 1;
  }
  return true;
}

function parseInteger(token) {
  if (token === undefined || token === null || token.length === 0) {
    return null;
  }
  let start = 0;
  if (token[0] === "-") {
    start = 1;
  }
  if (start >= token.length) {
    return null;
  }
  let digits = 0;
  for (let index = start; index < token.length; index += 1) {
    if (!isDigitChar(token[index])) {
      return null;
    }
    digits += 1;
  }
  if (digits === 0 || digits > 11) {
    return null;
  }
  const value = Number(token);
  if (value < MIN_VALUE || value > MAX_VALUE) {
    return null;
  }
  return value;
}

function parseUint(token) {
  const value = parseInteger(token);
  if (value === null || value < 0) {
    return null;
  }
  return value;
}

function commandOf(tokens) {
  if (tokens.length === 0) {
    return "";
  }
  return tokens[0].toUpperCase();
}

function tokenAt(tokens, index) {
  if (index < 0 || index >= tokens.length) {
    return undefined;
  }
  return tokens[index];
}

module.exports = {
  MAX_IDENT,
  MAX_VALUE,
  MIN_VALUE,
  tokenize,
  isAlphaChar,
  isDigitChar,
  isIdent,
  parseInteger,
  parseUint,
  commandOf,
  tokenAt,
};
