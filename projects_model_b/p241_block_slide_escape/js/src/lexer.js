"use strict";

const INT_MIN = -2147483647;
const INT_MAX = 2147483647;

function tokenizeLine(line) {
  const text = line.trim();
  if (text === "") return [];
  return text.split(/\s+/);
}

function parseIntStrict(text, lo = INT_MIN, hi = INT_MAX) {
  if (typeof text !== "string" || text.length === 0) return null;
  let index = 0;
  if (text[0] === "-" || text[0] === "+") index = 1;
  if (index >= text.length) return null;
  for (let cursor = index; cursor < text.length; cursor += 1) {
    const ch = text[cursor];
    if (ch < "0" || ch > "9") return null;
  }
  const value = Number(text);
  if (!Number.isFinite(value) || value < lo || value > hi) return null;
  return value;
}

function parsePair(text, lo = INT_MIN, hi = INT_MAX) {
  if (typeof text !== "string") return null;
  const parts = text.split(",");
  if (parts.length !== 2) return null;
  const row = parseIntStrict(parts[0], lo, hi);
  const col = parseIntStrict(parts[1], lo, hi);
  if (row === null || col === null) return null;
  return [row, col];
}

function parseKv(tokens, allowed, required = []) {
  const result = {};
  const allowedKeys = new Set(allowed);
  for (const token of tokens) {
    const split = token.indexOf("=");
    if (split <= 0 || split === token.length - 1) return null;
    const key = token.slice(0, split).toLowerCase();
    const value = token.slice(split + 1);
    if (!allowedKeys.has(key) || Object.prototype.hasOwnProperty.call(result, key)) {
      return null;
    }
    result[key] = value;
  }
  for (const key of required) {
    if (!Object.prototype.hasOwnProperty.call(result, key)) return null;
  }
  return result;
}

function decodeIntMap(params, keys, lo, hi) {
  const decoded = {};
  for (const key of keys) {
    const value = parseIntStrict(params[key], lo, hi);
    if (value === null) return null;
    decoded[key] = value;
  }
  return decoded;
}

function requireArity(tokens, count) {
  return tokens.length === count ? tokens : null;
}

module.exports = {
  tokenizeLine,
  parseIntStrict,
  parsePair,
  parseKv,
  decodeIntMap,
  requireArity
};
