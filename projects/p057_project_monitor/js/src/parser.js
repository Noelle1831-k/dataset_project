"use strict";

const INT_LIMIT = 1000000000;
const ID_MAX_LEN = 16;

function tokenize(line) {
  const parts = line.split(/\s+/);
  const tokens = [];
  for (let i = 0; i < parts.length; i += 1) {
    if (parts[i].length > 0) {
      tokens.push(parts[i]);
    }
  }
  return tokens;
}

function parseInteger(token) {
  if (token === undefined || token === null || token.length === 0) {
    return null;
  }
  let sign = 1;
  let body = token;
  const first = body.charAt(0);
  if (first === "-" || first === "+") {
    if (first === "-") {
      sign = -1;
    }
    body = body.slice(1);
  }
  if (body.length === 0 || body.length > 10) {
    return null;
  }
  let total = 0;
  for (let i = 0; i < body.length; i += 1) {
    const digit = body.charCodeAt(i) - 48;
    if (digit < 0 || digit > 9) {
      return null;
    }
    total = total * 10 + digit;
  }
  total = total * sign;
  if (total < -INT_LIMIT || total > INT_LIMIT) {
    return null;
  }
  return total;
}

function parseRange(token, low, high) {
  const value = parseInteger(token);
  if (value === null || value < low || value > high) {
    return null;
  }
  return value;
}

function isAsciiLetter(ch) {
  const code = ch.charCodeAt(0);
  if (code >= 65 && code <= 90) {
    return true;
  }
  if (code >= 97 && code <= 122) {
    return true;
  }
  return false;
}

function validId(token) {
  if (token.length === 0 || token.length > ID_MAX_LEN) {
    return false;
  }
  for (let i = 0; i < token.length; i += 1) {
    const ch = token.charAt(i);
    if (isAsciiLetter(ch)) {
      continue;
    }
    if (ch >= "0" && ch <= "9") {
      continue;
    }
    if (ch === "_") {
      continue;
    }
    return false;
  }
  return true;
}

function arity(tokens, expected) {
  return tokens.length === expected;
}

module.exports = { tokenize, parseInteger, parseRange, validId, arity, INT_LIMIT };
