"use strict";

const MAX_AMOUNT = 1000000000;
const MAX_ID_LEN = 16;
const MAX_CATEGORY_LEN = 20;

class LexError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function isWordChar(ch) {
  return /^[A-Za-z0-9_]$/.test(ch);
}

function decodeWord(token, maximum, code) {
  if (typeof token !== "string" || token.length === 0 || token.length > maximum) {
    throw new LexError(code);
  }
  for (const ch of token) {
    if (!isWordChar(ch)) {
      throw new LexError(code);
    }
  }
  return token.toLowerCase();
}

function tokenize(line) {
  return line.trim().split(/\s+/).filter((token) => token.length > 0);
}

function commandOf(tokens) {
  if (tokens.length === 0 || !/^[A-Za-z]+$/.test(tokens[0])) {
    throw new LexError("SYNTAX");
  }
  return tokens[0].toUpperCase();
}

function decodeId(token) {
  return decodeWord(token, MAX_ID_LEN, "BAD_ID");
}

function decodeCategory(token) {
  return decodeWord(token, MAX_CATEGORY_LEN, "BAD_CATEGORY");
}

function decodeInt(token, low, high, code) {
  if (typeof token !== "string" || !/^[0-9]+$/.test(token)) {
    throw new LexError(code);
  }
  const value = Number(token);
  if (!Number.isSafeInteger(value) || value < low || value > high) {
    throw new LexError(code);
  }
  return value;
}

function decodeAmount(token) {
  return decodeInt(token, 0, MAX_AMOUNT, "BAD_AMOUNT");
}

function decodeSteps(token) {
  return decodeInt(token, 1, 1000, "BAD_STEPS");
}

function decodeK(token) {
  return decodeInt(token, 1, 10000, "BAD_K");
}

module.exports = {
  LexError,
  tokenize,
  commandOf,
  decodeId,
  decodeCategory,
  decodeAmount,
  decodeSteps,
  decodeK,
};
