"use strict";

const MAX_DIGITS = 9;
const IDENT_MAX = 12;
const CATEGORY_MIN = 2;
const CATEGORY_MAX = 8;

function fail(code) {
  const error = new Error(code);
  error.code = code;
  throw error;
}

function tokenize(line) {
  const trimmed = line.trim();
  if (trimmed === "") {
    return [];
  }
  return trimmed.split(/\s+/);
}

function decodeInt(text, low, high) {
  const negative = text.startsWith("-");
  const body = negative ? text.slice(1) : text;
  if (!/^[0-9]+$/.test(body) || body.length > MAX_DIGITS) {
    fail("ERR ARG");
  }
  const value = parseInt(text, 10);
  if (value < low || value > high) {
    fail("ERR RANGE");
  }
  return value;
}

function decodeIdent(text) {
  if (text.length < 1 || text.length > IDENT_MAX) {
    fail("ERR ARG");
  }
  for (const ch of text) {
    const upper = ch >= "A" && ch <= "Z";
    const digit = ch >= "0" && ch <= "9";
    if (!upper && !digit && ch !== "_" && ch !== "-") {
      fail("ERR ARG");
    }
  }
  return text;
}

function decodeCategory(text) {
  if (text.length < CATEGORY_MIN || text.length > CATEGORY_MAX) {
    fail("ERR ARG");
  }
  for (const ch of text) {
    if (!(ch >= "A" && ch <= "Z")) {
      fail("ERR ARG");
    }
  }
  return text;
}

function parseOptions(tokens, allowed) {
  const options = {};
  for (const token of tokens) {
    const first = token.indexOf("=");
    if (first < 0 || token.lastIndexOf("=") !== first) {
      fail("ERR SYNTAX");
    }
    const key = token.slice(0, first);
    const value = token.slice(first + 1);
    if (value === "" || !Object.prototype.hasOwnProperty.call(allowed, key)) {
      fail("ERR ARG");
    }
    if (Object.prototype.hasOwnProperty.call(options, key)) {
      fail("ERR ARG");
    }
    options[key] = value;
  }
  return options;
}

function requireArity(tokens, expected) {
  if (tokens.length !== expected) {
    fail("ERR SYNTAX");
  }
}

module.exports = {
  fail,
  tokenize,
  decodeInt,
  decodeIdent,
  decodeCategory,
  parseOptions,
  requireArity,
};
