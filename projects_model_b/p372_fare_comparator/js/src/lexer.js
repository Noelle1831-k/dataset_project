"use strict";
// Token decoding and syntax guards for the fare comparator.
const MAX_ID = 24;

class InputError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function validId(value, limit = MAX_ID) {
  return typeof value === "string" && value.length > 0 &&
    value.length <= limit && /^[A-Za-z0-9_-]+$/.test(value);
}

function parseLine(line) {
  const parts = line.trim().split(/\s+/).filter((part) => part.length > 0);
  if (parts.length === 0) return { command: "", pairs: null };
  const command = parts[0].toUpperCase();
  if (!/^[A-Z]+$/.test(command)) throw new InputError("BAD_SYNTAX");
  const pairs = Object.create(null);
  for (const token of parts.slice(1)) {
    const at = token.indexOf("=");
    if (at <= 0 || at === token.length - 1) throw new InputError("BAD_SYNTAX");
    const key = token.slice(0, at);
    const value = token.slice(at + 1);
    if (!/^[A-Za-z0-9_]+$/.test(key)) throw new InputError("BAD_SYNTAX");
    if (Object.prototype.hasOwnProperty.call(pairs, key)) {
      throw new InputError("BAD_SYNTAX");
    }
    pairs[key] = value;
  }
  return { command, pairs };
}

function requireKeys(pairs, keys) {
  const actual = Object.keys(pairs);
  if (actual.length !== keys.length) throw new InputError("BAD_SYNTAX");
  for (const key of keys) {
    if (!Object.prototype.hasOwnProperty.call(pairs, key)) {
      throw new InputError("BAD_SYNTAX");
    }
  }
}

function intField(pairs, key, low, high) {
  const raw = pairs[key];
  if (typeof raw !== "string" || !/^-?[0-9]+$/.test(raw)) {
    throw new InputError("BAD_VALUE");
  }
  const value = Number(raw);
  if (!Number.isSafeInteger(value) || value < low || value > high) {
    throw new InputError("BAD_VALUE");
  }
  return value;
}

function textField(pairs, key, limit = MAX_ID) {
  const value = pairs[key];
  if (!validId(value, limit)) throw new InputError("BAD_VALUE");
  return value;
}

module.exports = { InputError, validId, parseLine, requireKeys, intField, textField };
