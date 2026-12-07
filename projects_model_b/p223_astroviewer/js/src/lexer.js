"use strict";

const MAX_TOKENS = 16;
const ID_PATTERN = /^[A-Za-z0-9_]{1,16}$/;
const WORD_PATTERN = /^[A-Za-z0-9_.-]{1,16}$/;
const KINDS = ["STAR", "PLANET", "GALAXY", "NEBULA", "CLUSTER"];

class LexError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function tokenize(line) {
  const text = line.trim();
  if (!text) {
    return [];
  }
  if (text.length > 512) {
    throw new LexError("SYNTAX");
  }
  const tokens = text.split(/\s+/);
  if (tokens.length > MAX_TOKENS) {
    throw new LexError("SYNTAX");
  }
  return tokens;
}

function decodeId(raw) {
  if (!ID_PATTERN.test(raw)) {
    throw new LexError("SYNTAX");
  }
  return raw;
}

function decodeWord(raw) {
  if (!WORD_PATTERN.test(raw)) {
    throw new LexError("SYNTAX");
  }
  return raw;
}

function decodeInt(raw, lo, hi) {
  let body = raw;
  let negative = false;
  if (body.startsWith("-")) {
    negative = true;
    body = body.slice(1);
  }
  if (!body || body.length > 6) {
    throw new LexError("SYNTAX");
  }
  for (const ch of body) {
    if (ch < "0" || ch > "9") {
      throw new LexError("SYNTAX");
    }
  }
  const magnitude = parseInt(body, 10);
  const value = negative ? -magnitude : magnitude;
  if (value < lo || value > hi) {
    throw new LexError("RANGE");
  }
  return value;
}

function decodeKind(raw) {
  const token = raw.toUpperCase();
  if (KINDS.indexOf(token) === -1) {
    throw new LexError("ARG");
  }
  return token;
}

function parsePairs(tokens, allowed) {
  const found = {};
  for (const tok of tokens) {
    const at = tok.indexOf("=");
    if (at <= 0 || at === tok.length - 1) {
      throw new LexError("SYNTAX");
    }
    const key = tok.slice(0, at);
    const value = tok.slice(at + 1);
    if (allowed.indexOf(key) === -1 || Object.prototype.hasOwnProperty.call(found, key)) {
      throw new LexError("SYNTAX");
    }
    found[key] = value;
  }
  return found;
}

function requireKeys(found, keys) {
  for (const key of keys) {
    if (!Object.prototype.hasOwnProperty.call(found, key)) {
      throw new LexError("ARG");
    }
  }
  return found;
}

module.exports = {
  LexError,
  tokenize,
  decodeId,
  decodeWord,
  decodeInt,
  decodeKind,
  parsePairs,
  requireKeys,
};
