"use strict";

const LOWER = "abcdefghijklmnopqrstuvwxyz";
const DIGITS = "0123456789";
const IDENT_EXTRA = "_";
const CMD_CHARS = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
const MAX_INT_DIGITS = 12;
const MAX_INT_VALUE = 1000000000000;

function tokenize(line) {
  const parts = [];
  let chunk = "";
  for (const ch of line) {
    if (ch === " " || ch === "\t" || ch === "\r" || ch === "\n") {
      if (chunk.length > 0) {
        parts.push(chunk);
        chunk = "";
      }
    } else {
      chunk += ch;
    }
  }
  if (chunk.length > 0) {
    parts.push(chunk);
  }
  return parts;
}

function isLowerIdent(text) {
  if (text.length === 0) {
    return false;
  }
  if (!LOWER.includes(text[0])) {
    return false;
  }
  for (const ch of text) {
    if (!LOWER.includes(ch) && !DIGITS.includes(ch) && ch !== IDENT_EXTRA) {
      return false;
    }
  }
  return true;
}

function isCommandWord(text) {
  if (text.length === 0) {
    return false;
  }
  for (const ch of text) {
    if (!CMD_CHARS.includes(ch) && ch !== IDENT_EXTRA) {
      return false;
    }
  }
  return true;
}

function parseDigits(text) {
  if (text.length === 0 || text.length > MAX_INT_DIGITS) {
    return { value: 0, ok: false };
  }
  let value = 0;
  for (const ch of text) {
    if (!DIGITS.includes(ch)) {
      return { value: 0, ok: false };
    }
    value = value * 10 + (ch.charCodeAt(0) - 48);
  }
  if (value > MAX_INT_VALUE) {
    return { value: 0, ok: false };
  }
  return { value, ok: true };
}

function parseRanged(text, low, high) {
  const parsed = parseDigits(text);
  if (!parsed.ok) {
    return { value: 0, ok: false };
  }
  if (parsed.value < low || parsed.value > high) {
    return { value: 0, ok: false };
  }
  return parsed;
}

function wantedArity(tokens, count) {
  return tokens.length === count;
}

function fail(code) {
  return "ERR " + code;
}

module.exports = {
  tokenize,
  isLowerIdent,
  isCommandWord,
  parseDigits,
  parseRanged,
  wantedArity,
  fail,
};
