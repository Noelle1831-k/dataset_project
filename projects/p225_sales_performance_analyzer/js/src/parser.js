"use strict";

const ID_MIN = 1;
const ID_MAX = 999999;
const AMOUNT_MIN = 100;
const AMOUNT_MAX = 100000000;
const UNITS_MIN = 1;
const UNITS_MAX = 1000000;
const WORD_MIN = 1;
const WORD_MAX = 16;
const REGION_MAX = 12;
const LIMIT_MIN = 1;
const LIMIT_MAX = 1000;

class AppError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function fail(code) {
  throw new AppError(code);
}

function tokenize(line) {
  const text = line.trim();
  if (text === "") {
    return [];
  }
  return text.split(/\s+/);
}

function allDigits(body) {
  let i = 0;
  while (i < body.length) {
    const ch = body[i];
    if (ch < "0" || ch > "9") {
      return false;
    }
    i += 1;
  }
  return true;
}

function parseInteger(token, lo, hi) {
  if (token === undefined || token === "") {
    fail("ARG");
  }
  let body = token;
  if (body[0] === "+" || body[0] === "-") {
    body = body.slice(1);
  }
  if (body === "" || !allDigits(body)) {
    fail("ARG");
  }
  const value = Number(token);
  if (!Number.isInteger(value)) {
    fail("ARG");
  }
  if (value < lo || value > hi) {
    fail("RANGE");
  }
  return value;
}

function asciiAlnum(ch) {
  if (ch >= "a" && ch <= "z") {
    return true;
  }
  if (ch >= "A" && ch <= "Z") {
    return true;
  }
  if (ch === "_") {
    return true;
  }
  return ch >= "0" && ch <= "9";
}

function validWord(token, maxLen) {
  if (token === undefined) {
    return false;
  }
  const n = token.length;
  if (n < WORD_MIN || n > maxLen) {
    return false;
  }
  for (const ch of token) {
    if (!asciiAlnum(ch)) {
      return false;
    }
  }
  return true;
}

function parseName(token) {
  if (!validWord(token, WORD_MAX)) {
    fail("ARG");
  }
  return token;
}

function parseRegion(token) {
  if (!validWord(token, REGION_MAX)) {
    fail("ARG");
  }
  return token;
}

function parseId(token) {
  return parseInteger(token, ID_MIN, ID_MAX);
}

function parseAmount(token) {
  return parseInteger(token, AMOUNT_MIN, AMOUNT_MAX);
}

function parseUnits(token) {
  return parseInteger(token, UNITS_MIN, UNITS_MAX);
}

function parseLimit(token) {
  return parseInteger(token, LIMIT_MIN, LIMIT_MAX);
}

function expectArgc(tokens, expected) {
  if (tokens.length !== expected) {
    fail("SYNTAX");
  }
  return true;
}

function expectRange(tokens, low, high) {
  const n = tokens.length;
  if (n < low || n > high) {
    fail("SYNTAX");
  }
  return n;
}

module.exports = {
  AppError, fail, tokenize, parseInteger, validWord,
  parseName, parseRegion, parseId, parseAmount, parseUnits,
  parseLimit, expectArgc, expectRange,
};
