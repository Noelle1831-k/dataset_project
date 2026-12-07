"use strict";

const MAX_TOKENS = 24;
const ID_PATTERN = /^[A-Za-z0-9_-]+$/;
const INT_PATTERN = /^[+-]?[0-9]+$/;
const DIGIT_PATTERN = /^[0-9]+$/;

class LexError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function tokenize(line) {
  const text = String(line).trim();
  return text.length === 0 ? [] : text.split(/\s+/);
}

function decodeFrame(line) {
  const tokens = tokenize(line);
  if (tokens.length === 0) {
    return { command: null, tokens: [] };
  }
  return { command: tokens[0].toUpperCase(), tokens: tokens.slice(1) };
}

function parseInteger(raw, low, high) {
  if (typeof raw !== "string" || !INT_PATTERN.test(raw)) {
    throw new LexError("BAD_ARG");
  }
  const body = raw.replace(/^[+-]/, "");
  if (!DIGIT_PATTERN.test(body)) {
    throw new LexError("BAD_ARG");
  }
  const value = Number.parseInt(raw, 10);
  if (!Number.isSafeInteger(value) || value < low || value > high) {
    throw new LexError("BAD_ARG");
  }
  return value;
}

function parsePairs(tokens, allowed) {
  const pairs = {};
  if (tokens.length > MAX_TOKENS) {
    throw new LexError("SYNTAX");
  }
  tokens.forEach((token) => {
    const first = token.indexOf("=");
    const last = token.lastIndexOf("=");
    if (first < 0 || first !== last) {
      throw new LexError("SYNTAX");
    }
    const key = token.slice(0, first);
    const value = token.slice(first + 1);
    if (key.length === 0 || value.length === 0) {
      throw new LexError("SYNTAX");
    }
    if (!allowed.has(key)) {
      throw new LexError("BAD_ARG");
    }
    if (Object.prototype.hasOwnProperty.call(pairs, key)) {
      throw new LexError("SYNTAX");
    }
    pairs[key] = value;
  });
  return pairs;
}

function validId(value) {
  return typeof value === "string" && value.length >= 1 &&
    value.length <= 12 && ID_PATTERN.test(value);
}

function validLabel(value, limit) {
  if (typeof value !== "string" || value.length < 1 || value.length > limit) {
    return false;
  }
  for (let index = 0; index < value.length; index += 1) {
    const code = value.charCodeAt(index);
    if (code < 33 || code > 126 || value[index] === "=") {
      return false;
    }
  }
  return true;
}

module.exports = {
  MAX_TOKENS,
  LexError,
  tokenize,
  decodeFrame,
  parseInteger,
  parsePairs,
  validId,
  validLabel,
};
