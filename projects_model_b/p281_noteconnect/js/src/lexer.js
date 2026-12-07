"use strict";

class LexError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function tokenize(line) {
  const tokens = line.trim().split(/\s+/);
  if (!tokens.length || tokens.length > 8) {
    throw new LexError("SYNTAX");
  }
  for (const token of tokens) {
    if (token.length > 32) {
      throw new LexError("BAD_ARG");
    }
  }
  return tokens;
}

function validName(token, limit = 32) {
  if (token.length < 1 || token.length > limit) {
    return false;
  }
  return /^[A-Za-z0-9_-]+$/.test(token);
}

function parseUint(token, low, high) {
  if (!/^\d+$/.test(token)) {
    throw new LexError("BAD_ARG");
  }
  const value = parseInt(token, 10);
  if (!Number.isInteger(value) || value < low || value > high) {
    throw new LexError("BAD_ARG");
  }
  return value;
}

function requireArity(tokens, expected) {
  if (tokens.length !== expected) {
    throw new LexError("SYNTAX");
  }
}

function commandName(tokens) {
  return tokens[0].toUpperCase();
}

module.exports = {
  LexError,
  tokenize,
  validName,
  parseUint,
  requireArity,
  commandName,
};
