"use strict";

const COMMAND_RE = /^[A-Za-z][A-Za-z0-9_]*$/;
const KEY_RE = /^[a-z][a-z0-9_]*$/;
const VALUE_RE = /^[A-Za-z0-9_.:+-]+$/;
const INTEGER_RE = /^[+-]?\d+$/;
const ID_RE = /^[A-Za-z0-9_-]+$/;

class LexError extends Error {
  constructor(code) {
    super(code);
    this.name = "LexError";
    this.code = code;
  }
}

function tokenize(line) {
  // Parse the command word and each strict key=value pair.
  const words = line.trim().split(/\s+/);
  if (words.length === 0 || words[0] === "") {
    throw new LexError("EMPTY");
  }
  const name = words[0];
  if (!COMMAND_RE.test(name)) {
    throw new LexError("SYNTAX");
  }
  const params = {};
  for (const word of words.slice(1)) {
    const parts = word.split("=");
    if (parts.length !== 2) {
      throw new LexError("SYNTAX");
    }
    const [key, raw] = parts;
    if (!KEY_RE.test(key) || raw.length === 0 || !VALUE_RE.test(raw)) {
      throw new LexError("SYNTAX");
    }
    if (Object.prototype.hasOwnProperty.call(params, key)) {
      throw new LexError("SYNTAX");
    }
    params[key] = raw;
  }
  return { name: name.toUpperCase(), params };
}

function parseIntBounded(raw, low, high) {
  // Reject decimals, unsafe magnitudes, and values outside the range.
  if (!INTEGER_RE.test(raw)) {
    throw new LexError("ARG");
  }
  const value = Number(raw);
  if (!Number.isSafeInteger(value)) {
    throw new LexError("RANGE");
  }
  if (value < low || value > high) {
    throw new LexError("RANGE");
  }
  return value;
}

function parseId(raw) {
  if (raw.length === 0 || raw.length > 16 || !ID_RE.test(raw)) {
    throw new LexError("ARG");
  }
  return raw;
}

function parseChoice(raw, choices) {
  const value = raw.toLowerCase();
  if (!choices.includes(value)) {
    throw new LexError("ARG");
  }
  return value;
}

function requireParams(params, keys) {
  for (const key of keys) {
    if (!Object.prototype.hasOwnProperty.call(params, key)) {
      throw new LexError("ARG");
    }
  }
}

function rejectExtra(params, allowed) {
  for (const key of Object.keys(params)) {
    if (!allowed.includes(key)) {
      throw new LexError("ARG");
    }
  }
}

module.exports = {
  LexError,
  tokenize,
  parseIntBounded,
  parseId,
  parseChoice,
  requireParams,
  rejectExtra,
};
