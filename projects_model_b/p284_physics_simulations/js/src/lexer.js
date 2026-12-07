"use strict";

// Strict protocol tokenization and scalar decoding helpers.
const ID_RE = /^[A-Za-z0-9_]+$/;
const INT_RE = /^-[0-9]+$|^[0-9]+$/;

function fail(code, detail) {
  const error = new Error(detail);
  error.code = code;
  return error;
}

function tokenize(line) {
  const trimmed = line.trim();
  return trimmed.length === 0 ? [] : trimmed.split(/\s+/);
}

function parseInteger(raw, low, high) {
  if (typeof raw !== "string" || !INT_RE.test(raw)) {
    throw fail("ARG", "integer expected");
  }
  const value = parseInt(raw, 10);
  if (value < low || value > high) {
    throw fail("ARG", "integer outside bounds");
  }
  return value;
}

function parseIdentifier(raw) {
  if (typeof raw !== "string" || raw.length > 32 || !ID_RE.test(raw)) {
    throw fail("ARG", "invalid identifier");
  }
  return raw;
}

function parsePairs(tokens) {
  const pairs = {};
  tokens.forEach((token) => {
    if (token.split("=").length !== 2) {
      throw fail("SYNTAX", "assignment expected");
    }
    const index = token.indexOf("=");
    const key = token.slice(0, index);
    const value = token.slice(index + 1);
    if (key.length === 0 || value.length === 0) {
      throw fail("SYNTAX", "empty assignment side");
    }
    if (Object.prototype.hasOwnProperty.call(pairs, key)) {
      throw fail("ARG", "duplicate key");
    }
    pairs[key] = value;
  });
  return pairs;
}

function selectKeys(pairs, allowed, required) {
  required.forEach((key) => {
    if (!Object.prototype.hasOwnProperty.call(pairs, key)) {
      throw fail("ARG", "missing " + key);
    }
  });
  Object.keys(pairs).forEach((key) => {
    if (!allowed.includes(key)) {
      throw fail("ARG", "unknown " + key);
    }
  });
  return pairs;
}

function readScalar(pairs, key, low, high, fallback) {
  if (!Object.prototype.hasOwnProperty.call(pairs, key)) {
    if (fallback === undefined) {
      throw fail("ARG", "missing " + key);
    }
    return fallback;
  }
  return parseInteger(pairs[key], low, high);
}

function readLiteral(pairs, key, choices, fallback) {
  if (!Object.prototype.hasOwnProperty.call(pairs, key)) {
    if (fallback === undefined) {
      throw fail("ARG", "missing " + key);
    }
    return fallback;
  }
  const value = pairs[key];
  if (!choices.includes(value)) {
    throw fail("ARG", "bad " + key);
  }
  return value;
}

module.exports = {
  tokenize, parseInteger, parseIdentifier, parsePairs,
  selectKeys, readScalar, readLiteral, fail,
};
