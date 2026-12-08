"use strict";

class LexError extends Error {
  constructor(code, detail) {
    super(detail || code);
    this.code = code;
  }
}

function tokenize(line) {
  return line.trim().split(/\s+/).filter((token) => token.length > 0);
}

function splitKeyValue(token) {
  const equals = token.indexOf("=");
  if (equals < 0) throw new LexError("SYNTAX", "missing equals");
  const key = token.slice(0, equals);
  const value = token.slice(equals + 1);
  if (!key || !value || value.indexOf("=") >= 0) {
    throw new LexError("SYNTAX", "bad key value");
  }
  return { key, value };
}

function parseKeyValues(tokens, allowed, required) {
  const args = {};
  for (const token of tokens) {
    const pair = splitKeyValue(token);
    if (!allowed.includes(pair.key)) throw new LexError("SYNTAX", "unknown key");
    if (args[pair.key] !== undefined) throw new LexError("SYNTAX", "duplicate key");
    args[pair.key] = pair.value;
  }
  for (const key of required) {
    if (args[key] === undefined) throw new LexError("BAD_ARG", "missing key");
  }
  return args;
}

function parseIntStrict(value, low, high) {
  if (typeof value !== "string" || !/^\d+$/.test(value)) {
    throw new LexError("BAD_ARG", "not an integer");
  }
  const number = Number(value);
  if (!Number.isSafeInteger(number) || number < low || number > high) {
    throw new LexError("BAD_ARG", "integer out of range");
  }
  return number;
}

function isTrackId(value) {
  if (typeof value !== "string" || value.length === 0 || value.length > 16) return false;
  if (!/[A-Za-z]/.test(value[0])) return false;
  for (let index = 1; index < value.length; index += 1) {
    if (!/[A-Za-z0-9_-]/.test(value[index])) return false;
  }
  return true;
}

module.exports = { LexError, tokenize, splitKeyValue, parseKeyValues, parseIntStrict, isTrackId };
