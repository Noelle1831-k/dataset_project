"use strict";

const ID_RE = /^[A-Za-z][A-Za-z0-9_]{0,11}$/;
const COLOR_RE = /^[0-9A-Fa-f]{6}$/;
const DIGITS_RE = /^[0-9]+$/;

class LexError extends Error {
  constructor(code) {
    super(code);
    this.name = "LexError";
    this.code = code;
  }
}

function fail(code) {
  throw new LexError(code);
}

function splitLine(line) {
  /** Tokenize a raw input line into an upper-case keyword and tokens. */
  const trimmed = line.trim();
  if (trimmed === "") {
    return { keyword: "", tokens: [] };
  }
  const parts = trimmed.split(/\s+/);
  return { keyword: parts[0].toUpperCase(), tokens: parts.slice(1) };
}

function parseFields(tokens, allowed) {
  /** Decode key=value tokens, rejecting unknown or duplicated keys. */
  const fields = {};
  for (const token of tokens) {
    const split = token.indexOf("=");
    if (split < 0) fail("BAD_ARG");
    const key = token.slice(0, split).toLowerCase();
    const value = token.slice(split + 1);
    if (key === "" || !allowed.includes(key)) fail("BAD_KEY");
    if (Object.prototype.hasOwnProperty.call(fields, key)) fail("BAD_ARG");
    fields[key] = value;
  }
  return fields;
}

function requireFields(fields, names) {
  /** Guard that every required key is present. */
  for (const name of names) {
    if (!(name in fields)) fail("BAD_ARG");
  }
}

function parseIntField(fields, key, low, high) {
  /** Decode a bounded non-negative base-10 integer field. */
  const raw = fields[key];
  if (!DIGITS_RE.test(raw)) fail("BAD_ARG");
  const value = Number(raw);
  if (value < low || value > high) fail("BAD_RANGE");
  return value;
}

function parseId(fields, key = "id") {
  const raw = fields[key];
  if (!ID_RE.test(raw)) fail("BAD_ID");
  return raw;
}

function parseColor(fields, key = "color") {
  const raw = fields[key];
  if (!COLOR_RE.test(raw)) fail("BAD_COLOR");
  return [parseInt(raw.slice(0, 2), 16), parseInt(raw.slice(2, 4), 16), parseInt(raw.slice(4, 6), 16)];
}

function parseType(fields, key = "type") {
  const raw = fields[key].toLowerCase();
  if (raw !== "linear" && raw !== "radial") fail("BAD_TYPE");
  return raw;
}

module.exports = {
  LexError,
  splitLine,
  parseFields,
  requireFields,
  parseIntField,
  parseId,
  parseColor,
  parseType,
};
