"use strict";

const MAX_LINE = 512;
const INT_RE = /^-?[0-9]+$/;
const ID_RE = /^[A-Za-z0-9_-]{1,16}$/;

class LexError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function tokenize(line) {
  if (line.length > MAX_LINE) {
    throw new LexError("SYNTAX");
  }
  return line.trim().split(/\s+/);
}

function parsePairs(tokens) {
  const pairs = {};
  for (const token of tokens) {
    const parts = token.split("=");
    if (parts.length !== 2 || parts[0].length === 0 || parts[1].length === 0) {
      throw new LexError("SYNTAX");
    }
    if (Object.prototype.hasOwnProperty.call(pairs, parts[0])) {
      throw new LexError("SYNTAX");
    }
    pairs[parts[0]] = parts[1];
  }
  return pairs;
}

function requirePairs(pairs, allowed, required) {
  for (const key of Object.keys(pairs)) {
    if (!allowed.includes(key)) {
      throw new LexError("ARG");
    }
  }
  for (const key of required) {
    if (!Object.prototype.hasOwnProperty.call(pairs, key)) {
      throw new LexError("ARG");
    }
  }
}

function decodeInt(text, low, high) {
  if (!INT_RE.test(text)) {
    throw new LexError("ARG");
  }
  const value = Number(text);
  if (!Number.isSafeInteger(value) || value < low || value > high) {
    throw new LexError("ARG");
  }
  return value;
}

function decodeId(text) {
  if (!ID_RE.test(text)) {
    throw new LexError("ARG");
  }
  return text;
}

function decodeChoice(text, allowed) {
  if (!allowed.includes(text)) {
    throw new LexError("ARG");
  }
  return text;
}

module.exports = {
  MAX_LINE, LexError, tokenize, parsePairs, requirePairs,
  decodeInt, decodeId, decodeChoice
};
