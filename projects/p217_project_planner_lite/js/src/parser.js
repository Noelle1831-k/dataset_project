"use strict";

const INT_LIMIT = 10;

function tokenize(line) {
  const trimmed = line.trim();
  if (trimmed.length === 0) {
    return [];
  }
  return trimmed.split(/\s+/);
}

function isIntToken(token) {
  if (token === null || token === undefined || token.length === 0) {
    return false;
  }
  let digits = token;
  if (token[0] === "-" || token[0] === "+") {
    digits = token.slice(1);
  }
  if (digits.length === 0 || digits.length > INT_LIMIT) {
    return false;
  }
  for (let i = 0; i < digits.length; i += 1) {
    const code = digits.charCodeAt(i);
    if (code < 48 || code > 57) {
      return false;
    }
  }
  return true;
}

function parseInteger(token) {
  if (!isIntToken(token)) {
    return null;
  }
  const negative = token[0] === "-";
  const digits = (token[0] === "-" || token[0] === "+") ? token.slice(1) : token;
  const value = parseInt(digits, 10);
  return negative ? -value : value;
}

function parseBounded(token, low, high) {
  const value = parseInteger(token);
  if (value === null || value < low || value > high) {
    return null;
  }
  return value;
}

function validArity(tokens, expected) {
  return Array.isArray(tokens) && tokens.length === expected;
}

module.exports = { tokenize, isIntToken, parseInteger, parseBounded, validArity };
