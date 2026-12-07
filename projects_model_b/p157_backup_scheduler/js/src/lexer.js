"use strict";

// Line tokenizer and typed decoders for the scheduler protocol.
const MAX_ID_LEN = 16;
const ID_PATTERN = /^[A-Za-z0-9_-]+$/;
const INT_PATTERN = /^[+-]?\d+$/;

class LexError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function tokenize(line) {
  const trimmed = line.trim();
  if (trimmed === "") return [];
  return trimmed.split(/\s+/);
}

function splitPairs(tokens) {
  const pairs = {};
  for (const token of tokens) {
    const pos = token.indexOf("=");
    if (pos <= 0 || pos === token.length - 1) throw new LexError("SYNTAX");
    const key = token.slice(0, pos);
    const value = token.slice(pos + 1);
    if (Object.prototype.hasOwnProperty.call(pairs, key)) throw new LexError("SYNTAX");
    pairs[key] = value;
  }
  return pairs;
}

function requireKeys(pairs, keys) {
  for (const key of keys) {
    if (!Object.prototype.hasOwnProperty.call(pairs, key)) throw new LexError("ARG_COUNT");
  }
}

function rejectUnknown(pairs, allowed) {
  for (const key of Object.keys(pairs)) {
    if (allowed.indexOf(key) < 0) throw new LexError("SYNTAX");
  }
}

function parseInteger(text, lo, hi, code) {
  const failure = code === undefined ? "BAD_INT" : code;
  if (!INT_PATTERN.test(text)) throw new LexError(failure);
  const value = Number(text);
  if (!Number.isSafeInteger(value) || value < lo || value > hi) throw new LexError(failure);
  return value;
}

function parseIdentifier(text) {
  if (typeof text !== "string") throw new LexError("BAD_ID");
  if (text.length < 1 || text.length > MAX_ID_LEN || !ID_PATTERN.test(text)) {
    throw new LexError("BAD_ID");
  }
  return text;
}

function parseCounters(raw, lo, hi, code) {
  return parseInteger(raw, lo, hi, code);
}

module.exports = {
  LexError,
  tokenize,
  splitPairs,
  requireKeys,
  rejectUnknown,
  parseInteger,
  parseIdentifier,
  parseCounters,
};
