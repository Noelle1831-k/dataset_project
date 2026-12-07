"use strict";

const MAX_ID_LEN = 16;
const MAX_NAME_LEN = 24;
const NUMERIC_FIELDS = ["loc", "cx", "dup", "cov", "style", "score"];

const FIELD_ALIASES = {
  loc: "loc",
  lines: "loc",
  cx: "cx",
  complexity: "cx",
  dup: "dup",
  duplication: "dup",
  cov: "cov",
  coverage: "cov",
  style: "style",
  violations: "style",
};

const FIELD_BOUNDS = {
  loc: [1, 100000],
  cx: [1, 1000],
  dup: [0, 10000],
  cov: [0, 10000],
  style: [0, 1000],
};

function splitFields(line) {
  const trimmed = line.trim();
  if (trimmed.length === 0) {
    return [];
  }
  return trimmed.split(/\s+/);
}

function isBlank(line) {
  return line.trim().length === 0;
}

function parseInteger(token) {
  if (!token) {
    return null;
  }
  let index = 0;
  if (token[0] === "+" || token[0] === "-") {
    index = 1;
  }
  if (index >= token.length) {
    return null;
  }
  const digits = token.slice(index);
  if (digits.length > 12) {
    return null;
  }
  for (let cursor = 0; cursor < digits.length; cursor += 1) {
    const ch = digits[cursor];
    if (ch < "0" || ch > "9") {
      return null;
    }
  }
  const value = Number(token);
  return Number.isInteger(value) ? value : null;
}

function parseBounded(token, low, high) {
  const value = parseInteger(token);
  if (value === null || value < low || value > high) {
    return null;
  }
  return value;
}

function validToken(token, maxLen) {
  if (!token || token.length > maxLen) {
    return false;
  }
  for (let index = 0; index < token.length; index += 1) {
    const ch = token[index];
    const isDigit = ch >= "0" && ch <= "9";
    const isLetter = (ch >= "a" && ch <= "z") || (ch >= "A" && ch <= "Z");
    const isMark = ch === "_" || ch === "-";
    if (!isDigit && !isLetter && !isMark) {
      return false;
    }
  }
  return true;
}

function validIdent(token) {
  return validToken(token, MAX_ID_LEN);
}

function normalizeField(token) {
  const field = FIELD_ALIASES[token];
  return field === undefined ? null : field;
}

function fieldValue(field, token) {
  const bounds = FIELD_BOUNDS[field];
  if (!bounds) {
    return null;
  }
  return parseBounded(token, bounds[0], bounds[1]);
}

module.exports = {
  MAX_ID_LEN,
  MAX_NAME_LEN,
  NUMERIC_FIELDS,
  splitFields,
  isBlank,
  parseInteger,
  parseBounded,
  validToken,
  validIdent,
  normalizeField,
  fieldValue,
};
