"use strict";

const MAX_ID_LEN = 16;
const MAX_NAME_LEN = 24;
const INT_RE = /^-?[0-9]+$/;
const IDENT_RE = /^[A-Za-z0-9_-]+$/;

function tokenizeLine(raw) {
  if (raw === undefined || raw === null || raw.trim() === "") {
    return null;
  }
  const tokens = raw.trim().split(/\s+/);
  return { tokens, command: tokens[0].toUpperCase() };
}

function parseIntStrict(token) {
  if (typeof token !== "string" || token.length > 12 || !INT_RE.test(token)) {
    return null;
  }
  const value = Number(token);
  return Number.isSafeInteger(value) ? value : null;
}

function boundedInt(token, low, high) {
  const value = parseIntStrict(token);
  if (value === null || value < low || value > high) {
    return null;
  }
  return value;
}

function validIdentifier(token, maxLen = MAX_NAME_LEN) {
  return typeof token === "string" && token.length > 0 &&
    token.length <= maxLen && IDENT_RE.test(token);
}

function expectArgs(parsed, count) {
  return parsed !== null && parsed.tokens.length === count + 1;
}

module.exports = {
  MAX_ID_LEN,
  MAX_NAME_LEN,
  tokenizeLine,
  parseIntStrict,
  boundedInt,
  validIdentifier,
  expectArgs,
};
