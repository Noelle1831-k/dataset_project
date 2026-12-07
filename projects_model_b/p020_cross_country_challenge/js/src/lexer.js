"use strict";

const ID_PATTERN = /^[A-Za-z][A-Za-z0-9_]{0,11}$/;
const INT_PATTERN = /^[+-]?[0-9]+$/;

const ERR = {
  SYNTAX: "ERR SYNTAX",
  ARG: "ERR ARG",
  DUP: "ERR DUP",
  NOT_FOUND: "ERR NOT_FOUND",
  EMPTY: "ERR EMPTY",
  LIMIT: "ERR LIMIT",
};

function splitTokens(text) {
  // Whitespace tokenizer; comment-only and blank lines collapse to nothing.
  const stripped = text.trim();
  if (stripped.length === 0 || stripped.startsWith("#")) {
    return [];
  }
  return stripped.split(/\s+/);
}

function parseLine(text) {
  // Produce a verb/argument view, or null when the line carries no work.
  const tokens = splitTokens(text);
  if (tokens.length === 0) {
    return null;
  }
  return { verb: tokens[0].toUpperCase(), args: tokens.slice(1) };
}

function isValidId(text) {
  // Rig identifiers: leading letter then up to eleven alphanumerics.
  return ID_PATTERN.test(text);
}

function parseIntBounded(text, low, high) {
  // Strict decimal decode with an inclusive range gate.
  if (!INT_PATTERN.test(text)) {
    return { value: null, error: ERR.ARG };
  }
  const value = Number(text);
  if (!Number.isSafeInteger(value) || value < low || value > high) {
    return { value: null, error: ERR.ARG };
  }
  return { value, error: null };
}

function checkArity(line, expected) {
  // Guard clause shared by every fixed-arity verb.
  if (line.args.length !== expected) {
    return ERR.SYNTAX;
  }
  return null;
}

function cmpText(a, b) {
  // Deterministic ASCII comparison for tie-breaking sorts.
  if (a < b) {
    return -1;
  }
  if (a > b) {
    return 1;
  }
  return 0;
}

module.exports = {
  ERR,
  splitTokens,
  parseLine,
  isValidId,
  parseIntBounded,
  checkArity,
  cmpText,
};
