"use strict";

const COMMAND_RE = /^[A-Z][A-Z0-9_]*$/;
const KEY_RE = /^[a-z][a-z0-9_]*$/;

class LexError extends Error {
  constructor(code, detail = "") {
    super(detail);
    this.name = "LexError";
    this.code = code;
  }
}

function lexLine(raw) {
  const line = String(raw).trim();
  if (line.length === 0) return null;
  const parts = line.split(/\s+/);
  const command = parts[0].toUpperCase();
  if (!COMMAND_RE.test(command)) throw new LexError("BAD_SYNTAX", "command");
  const args = {};
  for (let index = 1; index < parts.length; index += 1) {
    const token = parts[index];
    const splitAt = token.indexOf("=");
    if (splitAt < 0) throw new LexError("BAD_SYNTAX", "token");
    const key = token.slice(0, splitAt);
    const value = token.slice(splitAt + 1);
    if (key.length === 0 || value.length === 0 || !KEY_RE.test(key)) {
      throw new LexError("BAD_SYNTAX", "key");
    }
    if (Object.prototype.hasOwnProperty.call(args, key)) {
      throw new LexError("BAD_SYNTAX", "duplicate");
    }
    args[key] = value;
  }
  return { command, args };
}

function ensureKeys(args, allowed) {
  for (const key of Object.keys(args)) {
    if (!allowed.includes(key)) throw new LexError("BAD_ARG", key);
  }
}

function parseIntStrict(args, key, required = false, fallback = null, low = null, high = null) {
  if (!Object.prototype.hasOwnProperty.call(args, key)) {
    if (required) throw new LexError("BAD_ARG", key);
    return fallback;
  }
  const raw = args[key];
  const body = raw[0] === "+" || raw[0] === "-" ? raw.slice(1) : raw;
  if (body.length === 0 || !/^\d+$/.test(body)) throw new LexError("BAD_VALUE", key);
  const value = Number(raw);
  if (!Number.isSafeInteger(value)) throw new LexError("BAD_VALUE", key);
  if (low !== null && value < low) throw new LexError("BAD_VALUE", key);
  if (high !== null && value > high) throw new LexError("BAD_VALUE", key);
  return value;
}

function parseEnum(args, key, choices, required = false, fallback = null) {
  if (!Object.prototype.hasOwnProperty.call(args, key)) {
    if (required) throw new LexError("BAD_ARG", key);
    return fallback;
  }
  const value = args[key];
  if (!choices.includes(value)) throw new LexError("BAD_VALUE", key);
  return value;
}

module.exports = { LexError, lexLine, ensureKeys, parseIntStrict, parseEnum };
