"use strict";

class LexError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function tokenize(line) {
  const text = line.trim();
  if (!text) return [];
  const tokens = text.split(/\s+/);
  if (tokens.length > 12) throw new LexError("SYNTAX");
  for (const token of tokens) {
    if (token.length > 63) throw new LexError("SYNTAX");
  }
  return tokens;
}

function parsePairs(tokens) {
  const pairs = {};
  for (const token of tokens) {
    const split = token.indexOf("=");
    if (split <= 0 || split !== token.lastIndexOf("=") || split === token.length - 1) {
      throw new LexError("SYNTAX");
    }
    const key = token.slice(0, split);
    const value = token.slice(split + 1);
    if (Object.prototype.hasOwnProperty.call(pairs, key)) throw new LexError("SYNTAX");
    pairs[key] = value;
  }
  return pairs;
}

function onlyKeys(pairs, allowed) {
  const keys = Object.keys(pairs);
  if (keys.length !== allowed.length) throw new LexError("SYNTAX");
  for (const key of keys) {
    if (!allowed.includes(key)) throw new LexError("SYNTAX");
  }
}

function parseInteger(value) {
  if (!/^[+-]?\d+$/.test(value)) throw new LexError("BAD_ARG");
  const number = Number(value);
  if (!Number.isSafeInteger(number)) throw new LexError("RANGE");
  return number;
}

function bounded(pairs, key, low, high) {
  if (!(key in pairs)) throw new LexError("SYNTAX");
  const value = parseInteger(pairs[key]);
  if (value < low || value > high) throw new LexError("RANGE");
  return value;
}

module.exports = { LexError, tokenize, parsePairs, onlyKeys, parseInteger, bounded };
