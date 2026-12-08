// Line tokenizer and typed decoders for the dependency analyzer.
"use strict";

const MODULE_RE = /^[A-Za-z0-9_.:-]{1,32}$/;
const IDINT_RE = /^[0-9]{1,7}$/;
const SIGNED_RE = /^[+-]?[0-9]{1,7}$/;

class TokenError extends Error {
  constructor(code) {
    super(code);
    this.name = "TokenError";
    this.code = code;
  }
}

function splitLine(raw) {
  return raw.trim().split(/\s+/).filter((tok) => tok.length > 0);
}

function decodeModule(tok) {
  if (typeof tok !== "string" || !MODULE_RE.test(tok)) {
    throw new TokenError("BAD_NAME");
  }
  return tok;
}

function decodeCount(tok, lo, hi) {
  if (typeof tok !== "string" || !IDINT_RE.test(tok)) {
    throw new TokenError("BAD_INT");
  }
  const value = parseInt(tok, 10);
  if (value < lo || value > hi) {
    throw new TokenError("OUT_OF_RANGE");
  }
  return value;
}

function decodeSigned(tok, lo, hi) {
  if (typeof tok !== "string" || !SIGNED_RE.test(tok)) {
    throw new TokenError("BAD_INT");
  }
  const value = parseInt(tok, 10);
  if (value < lo || value > hi) {
    throw new TokenError("OUT_OF_RANGE");
  }
  return value;
}

function decodeOptionalCount(tokens, index, fallback, lo, hi) {
  if (index >= tokens.length) {
    return fallback;
  }
  return decodeCount(tokens[index], lo, hi);
}

function expectArity(tokens, exact) {
  if (tokens.length !== exact) {
    throw new TokenError("BAD_ARITY");
  }
  return true;
}

function expectRangeArity(tokens, lo, hi) {
  if (tokens.length < lo || tokens.length > hi) {
    throw new TokenError("BAD_ARITY");
  }
  return true;
}

function canonicalCommand(tok) {
  if (typeof tok !== "string" || tok.length === 0 || !/^[A-Za-z]+$/.test(tok)) {
    throw new TokenError("BAD_CMD");
  }
  return tok.toUpperCase();
}

function splitCsv(text) {
  return text.split(",").filter((part) => part.length > 0);
}

module.exports = {
  TokenError,
  splitLine,
  decodeModule,
  decodeCount,
  decodeSigned,
  decodeOptionalCount,
  expectArity,
  expectRangeArity,
  canonicalCommand,
  splitCsv,
};
