"use strict";

const ID_CHARS = /^[a-z0-9_]+$/;

class ParseError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function parseLine(line) {
  const parts = line.trim().split(/\s+/).filter(Boolean);
  if (parts.length === 0) return { cmd: null, pairs: null, error: null };
  const cmd = parts[0].toUpperCase();
  const pairs = {};
  for (const token of parts.slice(1)) {
    const split = token.split("=");
    if (split.length !== 2) return { cmd, pairs: null, error: new ParseError("SYNTAX") };
    const [rawKey, value] = split;
    if (!rawKey || !value) return { cmd, pairs: null, error: new ParseError("SYNTAX") };
    const key = rawKey.toLowerCase();
    if (Object.prototype.hasOwnProperty.call(pairs, key)) {
      return { cmd, pairs: null, error: new ParseError("DUP_KEY") };
    }
    pairs[key] = value;
  }
  return { cmd, pairs, error: null };
}

function checkKeys(pairs, allowed) {
  for (const key of Object.keys(pairs)) {
    if (!allowed.includes(key)) throw new ParseError("BAD_KEY");
  }
}

function decodeInt(pairs, key, minimum, maximum, required = true) {
  if (!Object.prototype.hasOwnProperty.call(pairs, key)) {
    if (required) throw new ParseError("MISSING_ARG");
    return null;
  }
  const text = pairs[key];
  if (!/^-?[0-9]+$/.test(text)) throw new ParseError("BAD_VALUE");
  const value = Number(text);
  if (!Number.isSafeInteger(value) || value < minimum || value > maximum) {
    throw new ParseError("RANGE");
  }
  return value;
}

function decodeId(pairs, key = "id", required = true) {
  if (!Object.prototype.hasOwnProperty.call(pairs, key)) {
    if (required) throw new ParseError("MISSING_ARG");
    return null;
  }
  const value = pairs[key];
  if (value.length < 1 || value.length > 12 || !ID_CHARS.test(value)) {
    throw new ParseError("BAD_ID");
  }
  return value;
}

function decodeEnum(pairs, key, choices, code, required = true) {
  if (!Object.prototype.hasOwnProperty.call(pairs, key)) {
    if (required) throw new ParseError("MISSING_ARG");
    return null;
  }
  const value = pairs[key].toUpperCase();
  if (!choices.includes(value)) throw new ParseError(code);
  return value;
}

module.exports = { ParseError, parseLine, checkKeys, decodeInt, decodeId, decodeEnum };
