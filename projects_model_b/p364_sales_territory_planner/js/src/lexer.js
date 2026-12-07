"use strict";

class LexError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function splitTokens(line) {
  const trimmed = line.trim();
  return trimmed.length === 0 ? [] : trimmed.split(/\s+/);
}

function validToken(value, limit) {
  if (typeof value !== "string" || value.length === 0 || value.length > limit) {
    return false;
  }
  return /^[A-Za-z0-9_-]+$/.test(value);
}

function normalizeCode(value) {
  if (!validToken(value, 32)) throw new LexError("ARG");
  return value.toUpperCase();
}

function normalizeRep(value) {
  if (!validToken(value, 24)) throw new LexError("ARG");
  return value.toLowerCase();
}

function parseIntToken(value) {
  if (typeof value !== "string" || value.length === 0) throw new LexError("ARG");
  let sign = 1;
  let body = value;
  if (body[0] === "-") {
    sign = -1;
    body = body.slice(1);
  }
  if (body.length === 0) throw new LexError("ARG");
  let total = 0;
  for (let i = 0; i < body.length; i += 1) {
    const code = body.charCodeAt(i);
    if (code < 48 || code > 57) throw new LexError("ARG");
    total = total * 10 + (code - 48);
    if (total > 1e12) throw new LexError("RANGE");
  }
  return sign * total;
}

function parseIntArg(raw, low, high) {
  const value = parseIntToken(raw);
  if (value < low || value > high) throw new LexError("RANGE");
  return value;
}

function parsePairs(tokens, allowed) {
  const pairs = {};
  for (const token of tokens) {
    const pieces = token.split("=");
    if (pieces.length !== 2 || pieces[0].length === 0 || pieces[1].length === 0) {
      throw new LexError("SYNTAX");
    }
    const key = pieces[0].toLowerCase();
    if (!allowed.includes(key)) throw new LexError("SYNTAX");
    if (Object.prototype.hasOwnProperty.call(pairs, key)) throw new LexError("SYNTAX");
    pairs[key] = pieces[1];
  }
  return pairs;
}

module.exports = {
  LexError, splitTokens, validToken, normalizeCode, normalizeRep,
  parseIntToken, parseIntArg, parsePairs,
};
