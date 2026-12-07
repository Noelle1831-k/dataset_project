"use strict";

const MAX_TOKENS = 18;
const ID_PATTERN = /^[A-Za-z0-9_-]{1,16}$/;
const DECIMAL_PATTERN = /^[+-]?[0-9]+$/;
const COMMAND_PATTERN = /^[A-Z]+$/;
const KEY_PATTERN = /^[a-z_]+$/;

class ParseError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function tokenize(line) {
  const parts = line.split(/\s+/);
  if (parts.length === 0 || parts.length > MAX_TOKENS) {
    throw new ParseError("SYNTAX");
  }
  const command = parts[0];
  if (!COMMAND_PATTERN.test(command)) {
    throw new ParseError("SYNTAX");
  }
  const pairs = Object.create(null);
  for (let index = 1; index < parts.length; index += 1) {
    const part = parts[index];
    const splitAt = part.indexOf("=");
    if (splitAt <= 0) {
      throw new ParseError("SYNTAX");
    }
    const key = part.slice(0, splitAt);
    const value = part.slice(splitAt + 1);
    if (!KEY_PATTERN.test(key) || Object.prototype.hasOwnProperty.call(pairs, key)) {
      throw new ParseError("SYNTAX");
    }
    pairs[key] = value;
  }
  return { command, pairs };
}

function parseInteger(text) {
  if (typeof text !== "string" || !DECIMAL_PATTERN.test(text)) {
    throw new ParseError("SYNTAX");
  }
  const value = Number(text);
  if (!Number.isSafeInteger(value)) {
    throw new ParseError("RANGE");
  }
  return value;
}

function ensureKeys(pairs, allowed) {
  const accepted = new Set(allowed);
  for (const key of Object.keys(pairs)) {
    if (!accepted.has(key)) {
      throw new ParseError("SYNTAX");
    }
  }
}

function requireId(pairs, key) {
  const value = pairs[key];
  if (typeof value !== "string" || !ID_PATTERN.test(value)) {
    throw new ParseError("SYNTAX");
  }
  return value;
}

function requireInt(pairs, key, low, high) {
  if (!Object.prototype.hasOwnProperty.call(pairs, key)) {
    throw new ParseError("SYNTAX");
  }
  const value = parseInteger(pairs[key]);
  if (value < low || value > high) {
    throw new ParseError("RANGE");
  }
  return value;
}

function optionalInt(pairs, key, low, high, fallback) {
  if (!Object.prototype.hasOwnProperty.call(pairs, key)) {
    return fallback;
  }
  return requireInt(pairs, key, low, high);
}

module.exports = {
  ParseError,
  tokenize,
  ensureKeys,
  requireId,
  requireInt,
  optionalInt,
};
