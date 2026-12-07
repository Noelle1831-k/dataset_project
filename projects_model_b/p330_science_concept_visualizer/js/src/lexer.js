"use strict";

const INT_PATTERN = /^[+-]?[0-9]+$/;
const SAFE_LIMIT = 9007199254740991;

class ProtocolError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function fail(code) {
  throw new ProtocolError(code);
}

function tokenize(raw) {
  const text = String(raw).trim();
  if (text.length === 0) return [];
  return text.split(/\s+/);
}

function parseInteger(token) {
  if (typeof token !== "string" || !INT_PATTERN.test(token)) return null;
  const value = Number(token);
  if (!Number.isSafeInteger(value) || Math.abs(value) > SAFE_LIMIT) return null;
  return value;
}

function parsePairs(tokens, allowed) {
  const pairs = {};
  for (const token of tokens) {
    const split = token.indexOf("=");
    if (split <= 0 || split === token.length - 1) fail("SYNTAX");
    const key = token.slice(0, split).toLowerCase();
    const value = token.slice(split + 1);
    if (!allowed.has(key)) fail("KEY");
    if (Object.prototype.hasOwnProperty.call(pairs, key)) fail("KEY");
    pairs[key] = value;
  }
  return pairs;
}

function parseRange(token, lower, upper) {
  const value = parseInteger(token);
  if (value === null || value < lower || value > upper) return null;
  return value;
}

module.exports = {
  ProtocolError, fail, tokenize, parseInteger, parsePairs, parseRange,
};
