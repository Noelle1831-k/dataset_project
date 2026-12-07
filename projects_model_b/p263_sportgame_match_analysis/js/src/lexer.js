"use strict";

const MAX_LINE = 512;
const MAX_ID_LEN = 12;
const MAX_TOKEN_LEN = 16;
const INT_MAG_LIMIT = 999999;
const ID_CHARS = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_-";
const WORD_CHARS = ID_CHARS;

function tokenize(line) {
  const text = line.trim();
  if (!text || text.startsWith("#")) {
    return { tokens: [], error: null };
  }
  if (text.length > MAX_LINE) {
    return { tokens: [], error: "LINE_TOO_LONG" };
  }
  return { tokens: text.split(/\s+/), error: null };
}

function parsePairs(tokens) {
  const pairs = {};
  for (const token of tokens) {
    const pos = token.indexOf("=");
    if (pos <= 0 || pos === token.length - 1) {
      return { pairs: null, error: "BAD_ARG" };
    }
    const key = token.slice(0, pos).toLowerCase();
    const value = token.slice(pos + 1);
    if (Object.prototype.hasOwnProperty.call(pairs, key)) {
      return { pairs: null, error: "BAD_ARG" };
    }
    pairs[key] = value;
  }
  return { pairs, error: null };
}

function decodeInt(text) {
  if (!text) {
    return null;
  }
  let body = text;
  if (body[0] === "+" || body[0] === "-") {
    body = body.slice(1);
  }
  if (!body || body.length > 9) {
    return null;
  }
  for (const ch of body) {
    if (ch < "0" || ch > "9") {
      return null;
    }
  }
  const value = parseInt(text, 10);
  if (value < -INT_MAG_LIMIT || value > INT_MAG_LIMIT) {
    return null;
  }
  return value;
}

function validId(text) {
  if (!text || text.length > MAX_ID_LEN) {
    return false;
  }
  for (const ch of text) {
    if (!ID_CHARS.includes(ch)) {
      return false;
    }
  }
  return true;
}

function validWord(text) {
  if (!text || text.length > MAX_TOKEN_LEN) {
    return false;
  }
  for (const ch of text) {
    if (!WORD_CHARS.includes(ch)) {
      return false;
    }
  }
  return true;
}

function normalizeId(text) {
  return text.toUpperCase();
}

function normalizeWord(text) {
  return text.toLowerCase();
}

function commandOf(tokens) {
  return tokens.length ? tokens[0].toUpperCase() : null;
}

function rejectUnknownKeys(pairs, allowed) {
  for (const key of Object.keys(pairs)) {
    if (!allowed.includes(key)) {
      return "UNKNOWN_FIELD";
    }
  }
  return null;
}

module.exports = {
  MAX_LINE, MAX_ID_LEN, MAX_TOKEN_LEN, INT_MAG_LIMIT,
  tokenize, parsePairs, decodeInt, validId, validWord,
  normalizeId, normalizeWord, commandOf, rejectUnknownKeys,
};
