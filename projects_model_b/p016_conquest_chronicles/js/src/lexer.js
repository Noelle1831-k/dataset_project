"use strict";

class LexError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function tokenize(raw) {
  return raw.trim().split(/\s+/);
}

function commandOf(tokens) {
  if (tokens.length === 0) {
    throw new LexError("SYNTAX");
  }
  return tokens[0].toUpperCase();
}

function requireArity(args, count) {
  if (args.length !== count) {
    throw new LexError("SYNTAX");
  }
}

function decodeInt(token) {
  const negative = token.startsWith("-");
  const body = negative ? token.slice(1) : token;
  if (body.length === 0 || body.length > 9 || !/^\d+$/.test(body)) {
    throw new LexError("SYNTAX");
  }
  return (negative ? -1 : 1) * parseInt(body, 10);
}

function boundedInt(token, low, high) {
  const value = decodeInt(token);
  if (value < low || value > high) {
    throw new LexError("RANGE");
  }
  return value;
}

function splitPair(token) {
  const at = token.indexOf("=");
  if (at <= 0 || at === token.length - 1) {
    throw new LexError("SYNTAX");
  }
  return [token.slice(0, at).toLowerCase(), token.slice(at + 1)];
}

module.exports = { LexError, tokenize, commandOf, requireArity,
  decodeInt, boundedInt, splitPair };
