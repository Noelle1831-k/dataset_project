"use strict";

const MAX_ID_LEN = 16;
const MAX_TARGET_LEN = 12;
const MAX_FEATURES = 8;

function tokenize(line) {
  const stripped = line.trim();
  return stripped.length === 0 ? [] : stripped.split(/\s+/);
}

function parsePairs(tokens) {
  const pairs = [];
  for (const token of tokens) {
    const eq = token.indexOf("=");
    if (eq < 0 || eq !== token.lastIndexOf("=")) return null;
    const key = token.slice(0, eq);
    const value = token.slice(eq + 1);
    if (key.length === 0 || value.length === 0) return null;
    pairs.push([key, value]);
  }
  return pairs;
}

function pairMap(pairs) {
  const out = {};
  for (const pair of pairs) out[pair[0]] = pair[1];
  return out;
}

function parseIntStrict(text, low, high) {
  if (!/^-?\d+$/.test(text)) return null;
  const body = text[0] === "-" ? text.slice(1) : text;
  if (body.length === 0 || body.length > 12) return null;
  const value = Number(text);
  if (!Number.isSafeInteger(value) || value < low || value > high) return null;
  return value;
}

function validIdent(text, limit) {
  if (typeof text !== "string" || text.length === 0 || text.length > limit) return false;
  return /^[A-Za-z0-9][A-Za-z0-9_-]*$/.test(text);
}

function parseId(text) {
  return validIdent(text, MAX_ID_LEN) ? text : null;
}

function parseTarget(text) {
  return validIdent(text, MAX_TARGET_LEN) ? text : null;
}

function parseRow(text) {
  const parts = text.split(",");
  if (parts.length < 1 || parts.length > MAX_FEATURES) return null;
  const values = [];
  for (const part of parts) {
    const value = parseIntStrict(part, -1000, 1000);
    if (value === null) return null;
    values.push(value);
  }
  return values;
}

function commandOf(tokens) {
  return tokens.length > 0 ? tokens[0].toUpperCase() : "";
}

function expectKeys(args, required) {
  const keys = Object.keys(args);
  if (keys.length !== required.length) return false;
  for (const key of required) {
    if (!Object.prototype.hasOwnProperty.call(args, key)) return false;
  }
  for (const key of keys) {
    if (required.indexOf(key) < 0) return false;
  }
  return true;
}

module.exports = {
  MAX_ID_LEN,
  MAX_TARGET_LEN,
  MAX_FEATURES,
  tokenize,
  parsePairs,
  pairMap,
  parseIntStrict,
  validIdent,
  parseId,
  parseTarget,
  parseRow,
  commandOf,
  expectKeys,
};
