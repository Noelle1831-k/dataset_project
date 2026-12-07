"use strict";

const KEY_RE = /^[a-z_]+$/;
const INT_RE = /^[0-9]+$/;
const TOKEN_RE = /^[A-Za-z0-9_-]{1,24}$/;

class LexError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function parseLine(line) {
  const raw = line.trim();
  if (!raw) return null;
  const parts = raw.split(/\s+/);
  const verb = parts[0].toUpperCase();
  const args = {};
  for (let index = 1; index < parts.length; index += 1) {
    const item = parts[index];
    const equals = item.indexOf("=");
    if (equals < 0) throw new LexError("SYNTAX");
    const key = item.slice(0, equals).toLowerCase();
    const value = item.slice(equals + 1);
    if (!KEY_RE.test(key) || !value) throw new LexError("SYNTAX");
    if (Object.prototype.hasOwnProperty.call(args, key)) throw new LexError("SYNTAX");
    args[key] = value;
  }
  return { verb, args };
}

function requireKeys(args, allowed, required) {
  for (const key of Object.keys(args)) {
    if (!allowed.includes(key)) throw new LexError("SYNTAX");
  }
  for (const key of required) {
    if (!Object.prototype.hasOwnProperty.call(args, key)) throw new LexError("SYNTAX");
  }
}

function readInt(args, key, low, high, required = true) {
  if (!Object.prototype.hasOwnProperty.call(args, key)) {
    if (required) throw new LexError("SYNTAX");
    return null;
  }
  const raw = args[key];
  if (!INT_RE.test(raw)) throw new LexError("BAD_ARG");
  const value = parseInt(raw, 10);
  if (!Number.isSafeInteger(value) || value < low || value > high) {
    throw new LexError("BAD_ARG");
  }
  return value;
}

function readToken(args, key, required = true, upper = false, lower = false) {
  if (!Object.prototype.hasOwnProperty.call(args, key)) {
    if (required) throw new LexError("SYNTAX");
    return null;
  }
  const raw = args[key];
  if (!TOKEN_RE.test(raw)) throw new LexError("BAD_ARG");
  if (upper) return raw.toUpperCase();
  if (lower) return raw.toLowerCase();
  return raw;
}

function readChoice(args, key, choices, required = true) {
  const value = readToken(args, key, required, false, true);
  if (value === null) return null;
  if (!choices.includes(value)) throw new LexError("BAD_ARG");
  return value;
}

module.exports = {
  LexError,
  parseLine,
  requireKeys,
  readInt,
  readToken,
  readChoice,
};
