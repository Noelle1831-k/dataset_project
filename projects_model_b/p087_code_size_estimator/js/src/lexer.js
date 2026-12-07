"use strict";

const MAX_INT = 1000000;

function tokenize(line) {
  const trimmed = line.trim();
  return trimmed.length === 0 ? [] : trimmed.split(/\s+/);
}

function splitPair(token) {
  const parts = token.split("=");
  if (parts.length !== 2 || parts[0].length === 0 || parts[1].length === 0) {
    return { key: null, value: null };
  }
  return { key: parts[0].toLowerCase(), value: parts[1] };
}

function decodeInt(raw) {
  if (typeof raw !== "string" || !/^[+-]?\d+$/.test(raw)) {
    return null;
  }
  const digits = raw[0] === "+" || raw[0] === "-" ? raw.slice(1) : raw;
  if (digits.length > 15) {
    return null;
  }
  const value = parseInt(raw, 10);
  return Number.isSafeInteger(value) ? value : null;
}

function decodeBounded(raw, low, high) {
  const value = decodeInt(raw);
  if (value === null || value < low || value > high) {
    return null;
  }
  return value;
}

function validId(raw) {
  return /^[A-Za-z0-9][A-Za-z0-9_-]{0,15}$/.test(raw);
}

function parsePairs(tokens) {
  const pairs = Object.create(null);
  for (const token of tokens) {
    const pair = splitPair(token);
    if (pair.key === null || pairs[pair.key] !== undefined) {
      return null;
    }
    pairs[pair.key] = pair.value;
  }
  return pairs;
}

module.exports = {
  MAX_INT,
  tokenize,
  splitPair,
  decodeInt,
  decodeBounded,
  validId,
  parsePairs,
};
