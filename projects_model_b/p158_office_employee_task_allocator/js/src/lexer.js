"use strict";

function fail(code) {
  const error = new Error(code);
  error.code = code;
  throw error;
}

const IDENT_PATTERN = /^[A-Za-z0-9_-]+$/;
const INT_PATTERN = /^-?\d+$/;

function tokenize(line) {
  return line.trim().split(/\s+/);
}

function hasField(fields, key) {
  return Object.prototype.hasOwnProperty.call(fields, key);
}

function parseFields(tokens) {
  const fields = {};
  for (const token of tokens) {
    const eq = token.indexOf("=");
    if (eq <= 0) {
      fail("SYNTAX");
    }
    const key = token.slice(0, eq);
    if (hasField(fields, key)) {
      fail("SYNTAX");
    }
    fields[key] = token.slice(eq + 1);
  }
  return fields;
}

function checkKeys(fields, allowed) {
  for (const key of Object.keys(fields)) {
    if (!allowed.includes(key)) {
      fail("SYNTAX");
    }
  }
}

function intField(fields, key, low, high, fallback) {
  if (!hasField(fields, key)) {
    if (fallback === undefined) {
      fail("MISSING_ARG");
    }
    return fallback;
  }
  const text = fields[key];
  if (!INT_PATTERN.test(text)) {
    fail("BAD_ARG");
  }
  const value = Number(text);
  if (value < low || value > high) {
    fail("RANGE");
  }
  return value;
}

function strField(fields, key, maxLength, fallback) {
  if (!hasField(fields, key)) {
    if (fallback === undefined) {
      fail("MISSING_ARG");
    }
    return fallback;
  }
  const value = fields[key];
  if (value.length === 0 || value.length > maxLength || !IDENT_PATTERN.test(value)) {
    fail("BAD_ARG");
  }
  return value;
}

function enumField(fields, key, choices, fallback) {
  if (!hasField(fields, key)) {
    if (fallback === undefined) {
      fail("MISSING_ARG");
    }
    return fallback;
  }
  const value = fields[key].toUpperCase();
  if (!choices.includes(value)) {
    fail("BAD_ARG");
  }
  return value;
}

module.exports = {
  fail,
  tokenize,
  parseFields,
  checkKeys,
  intField,
  strField,
  enumField,
};
