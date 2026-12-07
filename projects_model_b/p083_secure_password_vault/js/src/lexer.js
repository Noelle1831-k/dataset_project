"use strict";

const ID_CHARS = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789_-";
const MAX_ID = 32;
const MAX_VAULT = 24;
const MAX_SERVICE = 48;
const MAX_SECRET = 64;
const WHITESPACE_START = /^[\t\n\v\f\r \u001c-\u001f\u0085\u00a0\u1680\u2000-\u200a\u2028\u2029\u202f\u205f\u3000]+/u;
const WHITESPACE_END = /[\t\n\v\f\r \u001c-\u001f\u0085\u00a0\u1680\u2000-\u200a\u2028\u2029\u202f\u205f\u3000]+$/u;
const WHITESPACE_RUN = /[\t\n\v\f\r \u001c-\u001f\u0085\u00a0\u1680\u2000-\u200a\u2028\u2029\u202f\u205f\u3000]+/u;
const DECIMAL_ZEROES = [
  0x30, 0x660, 0x6F0, 0x7C0, 0x966, 0x9E6, 0xA66, 0xAE6, 0xB66, 0xBE6,
  0xC66, 0xCE6, 0xD66, 0xDE6, 0xE50, 0xED0, 0xF20, 0x1040, 0x1090, 0x17E0,
  0x1810, 0x1946, 0x19D0, 0x1A80, 0x1A90, 0x1B50, 0x1BB0, 0x1C40, 0x1C50,
  0xA620, 0xA8D0, 0xA900, 0xA9D0, 0xA9F0, 0xAA50, 0xABF0, 0xFF10,
  0x104A0, 0x10D30, 0x11066, 0x110F0, 0x11136, 0x111D0, 0x112F0, 0x11450,
  0x114D0, 0x11650, 0x116C0, 0x11730, 0x118E0, 0x11950, 0x11C50, 0x11D50,
  0x11DA0, 0x16A60, 0x16AC0, 0x16B50, 0x1D7CE, 0x1D7D8, 0x1D7E2, 0x1D7EC,
  0x1D7F6, 0x1E140, 0x1E2F0, 0x1E950, 0x1FBF0,
];

class LexError extends Error {
  constructor(code) {
    super(code);
    this.name = "LexError";
    this.code = code;
  }
}

function stripWhitespace(value) {
  return value.replace(WHITESPACE_START, "").replace(WHITESPACE_END, "");
}

function isAlphabetic(value) {
  return /^\p{L}+$/u.test(value);
}

function isAlphanumeric(value) {
  return /^[\p{L}\p{N}]+$/u.test(value);
}

function isPrintableAscii(value) {
  if (value.length === 0) {
    return false;
  }
  for (const ch of value) {
    const point = ch.codePointAt(0);
    if (point < 33 || point > 126) {
      return false;
    }
  }
  return true;
}

function isValidId(value) {
  if (value.length < 1 || value.length > MAX_ID) {
    return false;
  }
  return Array.from(value).every((ch) => ID_CHARS.includes(ch));
}

function isValidVault(value) {
  if (value.length < 1 || value.length > MAX_VAULT) {
    return false;
  }
  return Array.from(value).every((ch) => ID_CHARS.includes(ch));
}

function isValidService(value) {
  return value.length >= 1
    && value.length <= MAX_SERVICE
    && isPrintableAscii(value)
    && !value.includes("=");
}

function isValidSecret(value) {
  return value.length >= 1
    && value.length <= MAX_SECRET
    && isPrintableAscii(value);
}

function decimalDigit(ch) {
  const point = ch.codePointAt(0);
  for (const zero of DECIMAL_ZEROES) {
    if (point >= zero && point <= zero + 9) {
      return point - zero;
    }
  }
  return -1;
}

function toAsciiDigits(text) {
  return Array.from(text).map((ch) => {
    const digit = decimalDigit(ch);
    if (digit < 0) {
      throw new LexError("ARG");
    }
    return String(digit);
  }).join("");
}

function parseInteger(text, low, high) {
  if (typeof text !== "string" || text === "") {
    throw new LexError("ARG");
  }
  const negative = text[0] === "-";
  const body = negative ? text.slice(1) : text;
  if (body === "") {
    throw new LexError("ARG");
  }
  const digits = toAsciiDigits(body);
  const value = Number((negative ? "-" : "") + digits);
  if (!Number.isFinite(value) || value < low || value > high) {
    throw new LexError("ARG");
  }
  return value;
}

function ensureKeys(args, required = [], optional = []) {
  const allowed = new Set(required.concat(optional));
  const extras = Object.keys(args).filter((key) => !allowed.has(key));
  if (extras.length > 0) {
    throw new LexError("ARG");
  }
  const missing = required.filter((key) => !Object.prototype.hasOwnProperty.call(args, key));
  if (missing.length > 0) {
    throw new LexError("ARG");
  }
}

function tokenizeLine(line) {
  const clean = stripWhitespace(line);
  const parts = clean === "" ? [] : clean.split(WHITESPACE_RUN);
  if (parts.length === 0) {
    throw new LexError("SYNTAX");
  }
  const command = parts[0].toUpperCase();
  if (!isAlphabetic(command)) {
    throw new LexError("SYNTAX");
  }
  const args = Object.create(null);
  for (const token of parts.slice(1)) {
    if (!token.includes("=")) {
      throw new LexError("SYNTAX");
    }
    const separator = token.indexOf("=");
    const key = token.slice(0, separator);
    const value = token.slice(separator + 1);
    if (key === "" || value === "" || !isAlphanumeric(key.replace(/_/g, "a"))) {
      throw new LexError("SYNTAX");
    }
    if (Object.prototype.hasOwnProperty.call(args, key)) {
      throw new LexError("SYNTAX");
    }
    args[key] = value;
  }
  return { command, args };
}

module.exports = {
  LexError,
  stripWhitespace,
  isValidId,
  isValidVault,
  isValidService,
  isValidSecret,
  parseInteger,
  ensureKeys,
  tokenizeLine,
};
