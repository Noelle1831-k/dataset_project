"use strict";

const MAX_ABS_INT = 1000000000000000;
const MAX_WORD_LEN = 24;
const MAX_CMD_LEN = 12;
const WORD_RE = /^[A-Za-z][A-Za-z0-9_]*$/;
const INT_RE = /^-?[0-9]+$/;

class ProtocolError extends Error {
  constructor(code) {
    super(code);
    this.name = "ProtocolError";
    this.code = code || "BAD_SYNTAX";
  }
}

function fail(code) {
  throw new ProtocolError(code);
}

function tokenizeLine(line) {
  const trimmed = String(line).trim();
  if (trimmed === "") {
    return [];
  }
  return trimmed.split(/[ \t]+/);
}

function decodeWord(token, limit = MAX_WORD_LEN) {
  if (typeof token !== "string" || token.length > limit || !WORD_RE.test(token)) {
    fail("BAD_SYNTAX");
  }
  return token;
}

function decodeCommand(token) {
  return decodeWord(token, MAX_CMD_LEN).toUpperCase();
}

function decodeInt(token) {
  if (typeof token !== "string" || !INT_RE.test(token)) {
    fail("BAD_SYNTAX");
  }
  const value = Number(token);
  if (!Number.isSafeInteger(value) || Math.abs(value) > MAX_ABS_INT) {
    fail("BAD_SYNTAX");
  }
  return value;
}

function decodeIntIn(token, low, high) {
  const value = decodeInt(token);
  if (value < low || value > high) {
    fail("BAD_ARG");
  }
  return value;
}

function expectArity(tokens, low, high = low) {
  if (tokens.length < low || tokens.length > high) {
    fail("BAD_SYNTAX");
  }
  return tokens;
}

module.exports = {
  MAX_ABS_INT,
  MAX_WORD_LEN,
  MAX_CMD_LEN,
  ProtocolError,
  tokenizeLine,
  decodeWord,
  decodeCommand,
  decodeInt,
  decodeIntIn,
  expectArity,
};
