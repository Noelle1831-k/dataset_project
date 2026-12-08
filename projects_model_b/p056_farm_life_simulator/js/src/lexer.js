"use strict";

const MAX_TOKENS = 12;
const MAX_KEY = 24;
const MAX_RAW = 24;
const INT_PATTERN = /^-?\d+$/;

class LexError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
    this.name = "LexError";
  }
}

function splitLine(line) {
  const text = String(line).trim();
  if (text.length === 0) {
    return null;
  }
  const parts = text.split(/\s+/);
  if (parts.length > MAX_TOKENS) {
    throw new LexError("ERR BAD_TOKEN");
  }
  return { command: parts[0].toUpperCase(), tokens: parts.slice(1) };
}

function decodePairs(tokens) {
  const pairs = {};
  for (const token of tokens) {
    const at = token.indexOf("=");
    if (at < 0) {
      throw new LexError("ERR BAD_TOKEN");
    }
    const key = token.slice(0, at);
    const raw = token.slice(at + 1);
    if (key.length === 0 || key.length > MAX_KEY) {
      throw new LexError("ERR BAD_TOKEN");
    }
    if (Object.prototype.hasOwnProperty.call(pairs, key)) {
      throw new LexError("ERR DUP_KEY");
    }
    if (raw.length === 0 || raw.length > MAX_RAW) {
      throw new LexError("ERR BAD_VALUE");
    }
    pairs[key] = raw;
  }
  return pairs;
}

function decodeInt(raw, low, high) {
  if (raw === undefined) {
    throw new LexError("ERR MISSING_ARG");
  }
  if (!INT_PATTERN.test(raw)) {
    throw new LexError("ERR BAD_TYPE");
  }
  const value = Number(raw);
  if (value < low || value > high) {
    throw new LexError("ERR RANGE");
  }
  return value;
}

function decodeWord(raw, allowed, unknownCode) {
  if (raw === undefined) {
    throw new LexError("ERR MISSING_ARG");
  }
  const word = raw.toLowerCase();
  if (!/^[a-z]+$/.test(word)) {
    throw new LexError("ERR BAD_TYPE");
  }
  if (!allowed.includes(word)) {
    throw new LexError(unknownCode);
  }
  return word;
}

function optionalInt(pairs, key, fallback, low, high) {
  if (!Object.prototype.hasOwnProperty.call(pairs, key)) {
    return fallback;
  }
  return decodeInt(pairs[key], low, high);
}

module.exports = {
  MAX_TOKENS,
  MAX_KEY,
  MAX_RAW,
  LexError,
  splitLine,
  decodePairs,
  decodeInt,
  decodeWord,
  optionalInt,
};
