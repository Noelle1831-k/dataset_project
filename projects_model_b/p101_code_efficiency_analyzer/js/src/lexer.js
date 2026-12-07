"use strict";

const MAX_TOKENS = 12;
const INT_DIGITS = 12;

class TokenError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function splitVerb(line) {
  const text = line.trim();
  if (!text) throw new TokenError("EMPTY");
  const parts = text.split(/\s+/);
  const verb = parts[0].toUpperCase();
  if (!/^[A-Z]+$/.test(verb)) throw new TokenError("SYNTAX");
  if (parts.length > MAX_TOKENS) throw new TokenError("SYNTAX");
  return { verb, tokens: parts.slice(1) };
}

function parsePairs(tokens) {
  const fields = {};
  for (const item of tokens) {
    const eq = item.indexOf("=");
    if (eq <= 0 || eq !== item.lastIndexOf("=")) throw new TokenError("SYNTAX");
    const key = item.slice(0, eq).toLowerCase();
    const value = item.slice(eq + 1);
    if (!value || !/^[a-z0-9_]+$/.test(key)) throw new TokenError("SYNTAX");
    if (Object.prototype.hasOwnProperty.call(fields, key)) {
      throw new TokenError("SYNTAX");
    }
    fields[key] = value;
  }
  return fields;
}

function isDigits(text) {
  if (!text) return false;
  for (const ch of text) {
    if (ch < "0" || ch > "9") return false;
  }
  return true;
}

function decodeInt(text, low, high) {
  let raw = String(text).trim();
  let sign = 1;
  if (raw.startsWith("+")) {
    raw = raw.slice(1);
  } else if (raw.startsWith("-")) {
    sign = -1;
    raw = raw.slice(1);
  }
  if (!isDigits(raw)) throw new TokenError("BAD_ARG");
  if (raw.length > INT_DIGITS) throw new TokenError("RANGE");
  const value = sign * Number(raw);
  if (!Number.isSafeInteger(value)) throw new TokenError("RANGE");
  if (value < low || value > high) throw new TokenError("RANGE");
  return value;
}

function requireField(fields, key) {
  if (!Object.prototype.hasOwnProperty.call(fields, key)) {
    throw new TokenError("BAD_ARG");
  }
  return fields[key];
}

function requireChoice(fields, key, options) {
  const value = requireField(fields, key).toUpperCase();
  if (!options.includes(value)) throw new TokenError("BAD_ARG");
  return value;
}

module.exports = {
  TokenError,
  splitVerb,
  parsePairs,
  decodeInt,
  requireField,
  requireChoice,
};
