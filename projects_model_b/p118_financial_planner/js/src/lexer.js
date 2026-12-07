"use strict";

const MAX_TOKENS = 14;
const NAME_PATTERN = /^[A-Za-z][A-Za-z0-9_.-]{0,23}$/;

/** Stable, machine-readable lexing failure. */
class LexError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

/** Split a raw line into whitespace tokens, or null when blank. */
function tokenize(line) {
  const trimmed = line.trim();
  if (trimmed.length === 0) {
    return null;
  }
  const tokens = trimmed.split(/\s+/);
  if (tokens.length > MAX_TOKENS) {
    throw new LexError("BAD_SYNTAX");
  }
  return tokens;
}

/** Upper-case command word for case-insensitive dispatch. */
function commandOf(tokens) {
  return tokens[0].toUpperCase();
}

/** Decode `key=value` tokens, rejecting unknown or repeated keys. */
function parsePairs(tokens, allowed) {
  const pairs = {};
  for (const token of tokens.slice(1)) {
    const parts = token.split("=");
    if (parts.length !== 2 || parts[0].length === 0 || parts[1].length === 0) {
      throw new LexError("BAD_SYNTAX");
    }
    const key = parts[0];
    const value = parts[1];
    if (!allowed.includes(key)) {
      throw new LexError("BAD_ARG");
    }
    if (Object.prototype.hasOwnProperty.call(pairs, key)) {
      throw new LexError("BAD_ARG");
    }
    pairs[key] = value;
  }
  return pairs;
}

/** Ensure every required key is present. */
function requireKeys(pairs, keys) {
  for (const key of keys) {
    if (!Object.prototype.hasOwnProperty.call(pairs, key)) {
      throw new LexError("BAD_ARG");
    }
  }
  return pairs;
}

/** Strict base-10 integer decode inside an inclusive range. */
function decodeInt(text, low, high) {
  const match = /^([+-]?)(\d+)$/.exec(text);
  if (!match) {
    throw new LexError("BAD_ARG");
  }
  const magnitude = Number(match[2]);
  const value = match[1] === "-" ? -magnitude : magnitude;
  if (!Number.isSafeInteger(value) || value < low || value > high) {
    throw new LexError("BAD_ARG");
  }
  return value;
}

/** Bounded identifier decoder. */
function decodeName(text) {
  if (!NAME_PATTERN.test(text)) {
    throw new LexError("BAD_ARG");
  }
  return text;
}

/** Enumerated lower-case keyword decoder. */
function decodeChoice(text, options) {
  if (!options.includes(text)) {
    throw new LexError("BAD_ARG");
  }
  return text;
}

module.exports = {
  LexError,
  tokenize,
  commandOf,
  parsePairs,
  requireKeys,
  decodeInt,
  decodeName,
  decodeChoice,
};
