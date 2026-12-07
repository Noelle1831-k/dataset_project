"use strict";

const DIGITS = /^[0-9]+$/;
const ID_PATTERN = /^[A-Za-z0-9_]{1,24}$/;
const MAX_WORDS = 100000;
const MAX_TABLES = 1000;
const MAX_IMAGES = 1000;

function fail(code) {
  const err = new Error(code);
  err.code = code;
  throw err;
}

function splitLine(line) {
  return line.trim().split(" ").filter((token) => token.length > 0);
}

function parsePairs(tokens, allowed) {
  const pairs = {};
  for (const token of tokens) {
    const parts = token.split("=");
    if (parts.length !== 2 || parts[0] === "" || parts[1] === "") {
      fail("syntax");
    }
    const key = parts[0];
    const value = parts[1];
    if (allowed.indexOf(key) < 0) {
      fail("syntax");
    }
    if (Object.prototype.hasOwnProperty.call(pairs, key)) {
      fail("syntax");
    }
    pairs[key] = value;
  }
  return pairs;
}

function isDigits(raw) {
  return typeof raw === "string" && DIGITS.test(raw);
}

function parseIntStrict(raw, low, high) {
  if (!isDigits(raw)) {
    fail("bad");
  }
  const value = Number(raw);
  if (value < low || value > high) {
    fail("bad");
  }
  return value;
}

function parseId(raw) {
  if (!raw || !ID_PATTERN.test(raw)) {
    fail("bad");
  }
  return raw;
}

function requireKey(pairs, key) {
  if (!Object.prototype.hasOwnProperty.call(pairs, key)) {
    fail("syntax");
  }
  return pairs[key];
}

module.exports = {
  MAX_WORDS,
  MAX_TABLES,
  MAX_IMAGES,
  fail,
  splitLine,
  parsePairs,
  isDigits,
  parseIntStrict,
  parseId,
  requireKey,
};
