"use strict";
// Strict line tokenization and primitive argument decoding.
const ID_RE = /^[A-Za-z0-9_]{1,12}$/;
const INT_RE = /^-?\d+$/;

class LexError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function splitLine(line) {
  const tokens = line.trim().split(/\s+/);
  return { command: tokens[0].toUpperCase(), parts: tokens.slice(1) };
}

function decodePairs(parts) {
  const pairs = {};
  for (const part of parts) {
    if (part.split("=").length !== 2) throw new LexError("SYNTAX");
    const [rawKey, value] = part.split("=");
    const key = rawKey.toLowerCase();
    if (!key || !value) throw new LexError("SYNTAX");
    if (Object.prototype.hasOwnProperty.call(pairs, key)) throw new LexError("SYNTAX");
    pairs[key] = value;
  }
  return pairs;
}

function ensureKeys(pairs, allowed) {
  for (const key of Object.keys(pairs)) {
    if (!allowed.includes(key)) throw new LexError("BAD_ARG");
  }
}

function readInt(pairs, name, options = {}) {
  const { required = false, defaultValue = null, low = null, high = null } = options;
  if (!Object.prototype.hasOwnProperty.call(pairs, name)) {
    if (required) throw new LexError("BAD_ARG");
    return defaultValue;
  }
  const raw = pairs[name];
  if (!INT_RE.test(raw)) throw new LexError("BAD_ARG");
  const value = Number.parseInt(raw, 10);
  if (!Number.isSafeInteger(value)) throw new LexError("BAD_ARG");
  if (low !== null && value < low) throw new LexError("RANGE");
  if (high !== null && value > high) throw new LexError("RANGE");
  return value;
}

function readEnum(pairs, name, choices, options = {}) {
  const { required = false, defaultValue = null } = options;
  if (!Object.prototype.hasOwnProperty.call(pairs, name)) {
    if (required) throw new LexError("BAD_ARG");
    return defaultValue;
  }
  const value = pairs[name];
  if (!choices.includes(value)) throw new LexError("BAD_ARG");
  return value;
}

function readId(pairs, name = "id") {
  if (!Object.prototype.hasOwnProperty.call(pairs, name)) throw new LexError("BAD_ARG");
  const value = pairs[name];
  if (!ID_RE.test(value)) throw new LexError("BAD_ARG");
  return value;
}

module.exports = { LexError, splitLine, decodePairs, ensureKeys, readInt, readEnum, readId };
