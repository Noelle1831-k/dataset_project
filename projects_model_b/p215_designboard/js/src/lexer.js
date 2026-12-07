"use strict";

const MAX_TOKEN = 64;
const MAX_ID = 16;
const MAX_NOTE = 40;
const INT_MIN = -100000;
const INT_MAX = 100000;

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

function isAsciiAlnum(ch) {
  const code = ch.charCodeAt(0);
  return (code >= 48 && code <= 57) || (code >= 65 && code <= 90) ||
    (code >= 97 && code <= 122);
}

function tokenize(line) {
  const text = line.trim();
  if (!text) {
    return null;
  }
  if (text.length > 2048) {
    fail("SYNTAX");
  }
  const parts = text.split(/\s+/);
  const cmd = parts[0].toUpperCase();
  if (!cmd || cmd.length > 16) {
    fail("SYNTAX");
  }
  for (const ch of cmd) {
    if (ch < "A" || ch > "Z") {
      fail("SYNTAX");
    }
  }
  const pairs = {};
  for (let index = 1; index < parts.length; index += 1) {
    const item = parts[index];
    const eq = item.indexOf("=");
    if (eq <= 0 || eq === item.length - 1) {
      fail("SYNTAX");
    }
    const key = item.slice(0, eq);
    const value = item.slice(eq + 1);
    if (value.length > MAX_TOKEN || Object.prototype.hasOwnProperty.call(pairs, key)) {
      fail("SYNTAX");
    }
    pairs[key] = value;
  }
  return { cmd, pairs };
}

function decodeInt(text, lo = INT_MIN, hi = INT_MAX) {
  const body = text.length > 0 && (text[0] === "+" || text[0] === "-")
    ? text.slice(1) : text;
  if (!body || body.length > 9 || !/^[0-9]+$/.test(body)) {
    fail("BAD_NUM");
  }
  const value = parseInt(text, 10);
  if (value < lo || value > hi) {
    fail("BAD_NUM");
  }
  return value;
}

function decodeInts(text, count) {
  const parts = text.split(",");
  if (parts.length !== count) {
    fail("BAD_ARG");
  }
  return parts.map((part) => decodeInt(part));
}

function decodeId(text) {
  if (text.length < 1 || text.length > MAX_ID) {
    fail("BAD_ARG");
  }
  for (const ch of text) {
    if (!isAsciiAlnum(ch) && ch !== "_" && ch !== "-") {
      fail("BAD_ARG");
    }
  }
  return text;
}

function decodeNote(text) {
  if (!text || text.length > MAX_NOTE) {
    fail("BAD_ARG");
  }
  for (const ch of text) {
    if (!isAsciiAlnum(ch) && ch !== "_" && ch !== "-" && ch !== ".") {
      fail("BAD_ARG");
    }
  }
  return text;
}

function decodeEnum(text, allowed) {
  if (!allowed.includes(text)) {
    fail("BAD_ARG");
  }
  return text;
}

function hasKey(pairs, key) {
  return Object.prototype.hasOwnProperty.call(pairs, key);
}

function requireKey(pairs, key) {
  if (!hasKey(pairs, key)) {
    fail("BAD_ARG");
  }
  return pairs[key];
}

function rejectExtra(pairs, allowed) {
  for (const key of Object.keys(pairs)) {
    if (!allowed.includes(key)) {
      fail("BAD_ARG");
    }
  }
}

module.exports = {
  LexError,
  MAX_TOKEN,
  MAX_ID,
  MAX_NOTE,
  tokenize,
  decodeInt,
  decodeInts,
  decodeId,
  decodeNote,
  decodeEnum,
  hasKey,
  requireKey,
  rejectExtra,
};
