"use strict";

class LexError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

const IDENT_RE = /^[a-z][a-z0-9_]{1,11}$/;
const INT_RE = /^[+-]?[0-9]+$/;

function splitTokens(line) {
  return line.trim().split(/\s+/).filter((token) => token.length > 0);
}

function requireArity(tokens, expected, code) {
  const failure = code === undefined ? "ARGS" : code;
  if (tokens.length !== expected) {
    throw new LexError(failure);
  }
  return tokens;
}

function decodeInt(token, low, high, code) {
  const failure = code === undefined ? "RANGE" : code;
  if (typeof token !== "string" || !INT_RE.test(token)) {
    throw new LexError("BAD_INT");
  }
  const value = Number(token);
  if (!Number.isSafeInteger(value)) {
    throw new LexError(failure);
  }
  if (value < low || value > high) {
    throw new LexError(failure);
  }
  return value;
}

function decodeIdent(token) {
  if (typeof token !== "string" || !IDENT_RE.test(token)) {
    throw new LexError("BAD_TOKEN");
  }
  return token;
}

function decodeSkill(token, allowed) {
  if (!allowed.includes(token)) {
    throw new LexError("BAD_SKILL");
  }
  return token;
}

function decodeCommand(token) {
  if (!/^[A-Z]+$/.test(token)) {
    throw new LexError("BAD_CMD");
  }
  return token;
}

module.exports = {
  LexError,
  splitTokens,
  requireArity,
  decodeInt,
  decodeIdent,
  decodeSkill,
  decodeCommand,
};
