"use strict";

const WORD_RE = /^[A-Za-z0-9_-]+$/;
const INT_RE = /^[+-]?[0-9]+$/;

class LexError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function splitLine(line) {
  const text = line.trim();
  if (!text) throw new LexError("SYNTAX");
  const tokens = text.split(/\s+/);
  if (tokens.length > 12) throw new LexError("ARG");
  return tokens;
}

function parsePairs(tokens) {
  const pairs = {};
  for (const token of tokens) {
    if (!token.includes("=")) throw new LexError("SYNTAX");
    const at = token.indexOf("=");
    const key = token.slice(0, at);
    const value = token.slice(at + 1);
    if (!key || !value || Object.prototype.hasOwnProperty.call(pairs, key)) {
      throw new LexError("ARG");
    }
    pairs[key] = value;
  }
  return pairs;
}

function word(raw, low = 1, high = 24) {
  if (!WORD_RE.test(raw) || raw.length < low || raw.length > high) {
    throw new LexError("ARG");
  }
  return raw;
}

function parseIntStrict(raw, low, high) {
  if (!INT_RE.test(raw)) throw new LexError("TYPE");
  const value = Number(raw);
  if (!Number.isSafeInteger(value) || value < low || value > high) {
    throw new LexError("RANGE");
  }
  return value;
}

function checkKeys(pairs, required, optional = []) {
  const allowed = new Set(required.concat(optional));
  for (const key of Object.keys(pairs)) {
    if (!allowed.has(key)) throw new LexError("ARG");
  }
  for (const key of required) {
    if (!Object.prototype.hasOwnProperty.call(pairs, key)) {
      throw new LexError("ARG");
    }
  }
  return pairs;
}

module.exports = { LexError, splitLine, parsePairs, word, parseIntStrict, checkKeys };
