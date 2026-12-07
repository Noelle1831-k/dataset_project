"use strict";
const ELEMENTS = ["fire", "water", "earth", "air", "dark", "light"];

class LexError extends Error {}

function decodeInt(text) {
  if (typeof text !== "string" || !/^\d+$/.test(text)) throw new LexError("integer");
  const value = parseInt(text, 10);
  if (!Number.isSafeInteger(value) || value > 999999) throw new LexError("range");
  return value;
}

function tokenize(line) {
  return line.trim().length ? line.trim().split(/\s+/) : [];
}

function keyValues(tokens) {
  const pairs = {};
  for (const token of tokens.slice(1)) {
    const at = token.indexOf("=");
    if (at < 1 || at === token.length - 1) throw new LexError("pair");
    const key = token.slice(0, at);
    if (Object.prototype.hasOwnProperty.call(pairs, key)) throw new LexError("duplicate");
    pairs[key] = token.slice(at + 1);
  }
  return pairs;
}

function requireKeys(pairs, keys) {
  return keys.map((key) => {
    if (!Object.prototype.hasOwnProperty.call(pairs, key)) throw new LexError("missing");
    return pairs[key];
  });
}

function bounded(value, low, high) {
  if (value < low || value > high) throw new LexError("bounds");
  return value;
}

module.exports = { ELEMENTS, LexError, decodeInt, tokenize, keyValues, requireKeys, bounded };
