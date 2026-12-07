"use strict";

// Line tokenizer and typed decoders shared by every lab command handler.

const MAX_ID_LEN = 16;
const DIGIT_CAP = 12;
const INTEGER_PATTERN = /^[+-]?[0-9]+$/;
const ID_HEAD = /^[A-Za-z]$/;
const ID_BODY = /^[A-Za-z0-9_]$/;

class LexError extends Error {
  constructor(code, detail) {
    super(code);
    this.code = code;
    this.detail = detail || "";
  }
}

function splitLine(raw) {
  const trimmed = raw.trim();
  if (trimmed === "") {
    return [];
  }
  return trimmed.split(/\s+/);
}

function decodeInt(token, low, high, code) {
  if (token === undefined || token === null || token === "") {
    throw new LexError("SYNTAX", "empty-number");
  }
  if (!INTEGER_PATTERN.test(token)) {
    throw new LexError("SYNTAX", "not-integer");
  }
  const body = token[0] === "+" || token[0] === "-" ? token.slice(1) : token;
  if (body.length > DIGIT_CAP) {
    throw new LexError("RANGE", "too-long");
  }
  const value = parseInt(token, 10);
  if (value < low || value > high) {
    throw new LexError(code || "RANGE", "out-of-bounds");
  }
  return value;
}

function decodeId(token) {
  if (token === undefined || token === null || token === "") {
    throw new LexError("BAD_ID", "length");
  }
  if (token.length > MAX_ID_LEN) {
    throw new LexError("BAD_ID", "length");
  }
  if (!ID_HEAD.test(token[0])) {
    throw new LexError("BAD_ID", "head");
  }
  for (let index = 0; index < token.length; index += 1) {
    if (!ID_BODY.test(token[index])) {
      throw new LexError("BAD_ID", "char");
    }
  }
  return token;
}

function decodeKeyword(token, allowed, code) {
  if (token === undefined || !allowed.includes(token)) {
    throw new LexError(code || "BAD_VALUE", "vocab");
  }
  return token;
}

function expectArity(tokens, count) {
  if (tokens.length !== count) {
    throw new LexError("ARG_COUNT", "expected=" + String(count - 1));
  }
  return tokens;
}

module.exports = {
  LexError,
  splitLine,
  decodeInt,
  decodeId,
  decodeKeyword,
  expectArity,
};
