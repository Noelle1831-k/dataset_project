"use strict";

class LexError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function tokenize(line) {
  const text = line.trim();
  if (!text || text.length > 512 || !/^[\x00-\x7f]+$/.test(text)) {
    throw new LexError("SYNTAX");
  }
  const parts = text.split(/\s+/);
  const command = parts[0].toUpperCase();
  const pairs = {};
  for (const token of parts.slice(1)) {
    const pieces = token.split("=");
    if (pieces.length !== 2 || !pieces[0] || !pieces[1] || pieces[0] in pairs) {
      throw new LexError("SYNTAX");
    }
    pairs[pieces[0]] = pieces[1];
  }
  return { command, pairs };
}

function requireKeys(pairs, names) {
  if (Object.keys(pairs).length !== names.length ||
      !names.every((name) => Object.prototype.hasOwnProperty.call(pairs, name))) {
    throw new LexError("ARG");
  }
}

function parseInteger(pairs, key, low, high) {
  const raw = pairs[key];
  if (raw === undefined || !/^-?[0-9]+$/.test(raw)) {
    throw new LexError("ARG");
  }
  const value = parseInt(raw, 10);
  if (!Number.isSafeInteger(value) || value < low || value > high) {
    throw new LexError("ARG");
  }
  return value;
}

function validId(value) {
  return typeof value === "string" && /^[A-Za-z0-9]{1,12}$/.test(value);
}

function validWord(value, minimum = 2) {
  if (typeof value !== "string" || value.length < minimum || value.length > 20) {
    return false;
  }
  return /^[a-z]+$/.test(value);
}

function hasKey(pairs, key) {
  return Object.prototype.hasOwnProperty.call(pairs, key);
}

module.exports = { LexError, tokenize, requireKeys, parseInteger, validId, validWord, hasKey };
