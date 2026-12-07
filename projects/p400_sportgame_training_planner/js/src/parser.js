"use strict";

const ERR_SYNTAX = "ERR SYNTAX";
const ERR_ARG = "ERR ARG";
const ERR_NOINIT = "ERR NOINIT";
const ERR_NOTFOUND = "ERR NOTFOUND";
const ERR_CAPACITY = "ERR CAPACITY";
const ERR_NO_UNDO = "ERR NO_UNDO";

const DIGITS = "0123456789";
const NAME_CHARS = /^[A-Za-z0-9_-]$/;

function tokenize(line) {
  const text = line.trim();
  if (text.length === 0) {
    return [];
  }
  return text.split(/\s+/);
}

function parseInteger(token) {
  if (token === undefined || token === null || token.length === 0) {
    return null;
  }
  let sign = 1;
  let body = token;
  if (token.charAt(0) === "-") {
    sign = -1;
    body = token.slice(1);
  } else if (token.charAt(0) === "+") {
    body = token.slice(1);
  }
  if (body.length === 0) {
    return null;
  }
  let index = 0;
  while (index < body.length) {
    if (DIGITS.indexOf(body.charAt(index)) < 0) {
      return null;
    }
    index += 1;
  }
  const parsed = parseInt(body, 10);
  if (!Number.isFinite(parsed)) {
    return null;
  }
  return sign < 0 ? -parsed : parsed;
}

function parseBounded(token, low, high) {
  const value = parseInteger(token);
  if (value === null) {
    return null;
  }
  if (value < low || value > high) {
    return null;
  }
  return value;
}

function parseId(token) {
  return parseBounded(token, 1, 1000000);
}

function parseName(token, limit) {
  if (token === undefined || token === null) {
    return null;
  }
  if (token.length === 0 || token.length > limit) {
    return null;
  }
  let index = 0;
  while (index < token.length) {
    if (!NAME_CHARS.test(token.charAt(index))) {
      return null;
    }
    index += 1;
  }
  return token;
}

function arity(tokens, expected) {
  return tokens.length === expected;
}

module.exports = {
  ERR_SYNTAX,
  ERR_ARG,
  ERR_NOINIT,
  ERR_NOTFOUND,
  ERR_CAPACITY,
  ERR_NO_UNDO,
  tokenize,
  parseInteger,
  parseBounded,
  parseId,
  parseName,
  arity,
};
