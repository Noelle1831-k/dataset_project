"use strict";
// Line tokenizer, key=value decoder and bounded numeric field readers.

const TOKEN_MAX = 64;
const ID_RE = /^[A-Za-z0-9_-]{1,12}$/;
const CODE_RE = /^[A-Za-z][A-Za-z0-9]{0,6}$/;
const KEY_RE = /^[a-z][a-z0-9_]{0,15}$/;
const INT_RE = /^-?[0-9]{1,9}$/;
const MODES = ["car", "rail", "bus", "air"];

class LexError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function tokenize(line) {
  const tokens = line.trim().split(/\s+/);
  if (tokens.length === 0 || tokens[0] === "") throw new LexError("SYNTAX");
  if (tokens.length > 16) throw new LexError("SYNTAX");
  for (const token of tokens) {
    if (token.length > TOKEN_MAX) throw new LexError("SYNTAX");
  }
  return tokens;
}

function decodeKv(tokens) {
  const fields = {};
  for (const token of tokens) {
    const parts = token.split("=");
    if (parts.length !== 2) throw new LexError("SYNTAX");
    const key = parts[0];
    const raw = parts[1];
    if (!KEY_RE.test(key) || raw.length === 0) throw new LexError("SYNTAX");
    if (Object.prototype.hasOwnProperty.call(fields, key)) throw new LexError("SYNTAX");
    fields[key] = raw;
  }
  return fields;
}

function allowOnly(fields, allowed) {
  for (const key of Object.keys(fields)) {
    if (!allowed.includes(key)) throw new LexError("ARG");
  }
}

function hasAll(fields, keys) {
  for (const key of keys) {
    if (!(key in fields)) throw new LexError("ARG");
  }
  return true;
}

function parseIntField(fields, key, low, high, fallback) {
  if (!(key in fields)) {
    if (fallback === undefined) throw new LexError("ARG");
    return fallback;
  }
  const raw = fields[key];
  if (!INT_RE.test(raw)) throw new LexError("ARG");
  let value = parseInt(raw, 10);
  if (value === 0) value = 0;
  if (value < low || value > high) throw new LexError("RANGE");
  return value;
}

function parseId(fields, key) {
  if (!(key in fields)) throw new LexError("ARG");
  const raw = fields[key];
  if (!ID_RE.test(raw)) throw new LexError("RANGE");
  return raw;
}

function parseCode(fields, key) {
  if (!(key in fields)) throw new LexError("ARG");
  const raw = fields[key];
  if (!CODE_RE.test(raw)) throw new LexError("RANGE");
  return raw;
}

function parseMode(fields, key, fallback) {
  if (!(key in fields)) return fallback === undefined ? null : fallback;
  const raw = fields[key];
  if (!MODES.includes(raw)) throw new LexError("RANGE");
  return raw;
}

function optionalText(fields, key) {
  if (!(key in fields)) return null;
  return parseCode(fields, key);
}

module.exports = {
  LexError, MODES, tokenize, decodeKv, allowOnly, hasAll,
  parseIntField, parseId, parseCode, parseMode, optionalText,
};
